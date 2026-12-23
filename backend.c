#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#include "tree.h"
#include "utils.h"
#include "name_table.h"
#include "func_table.h"

struct BackendContext
{
    FILE*            out;
    struct NameTable vars;
    struct FuncTable funcs;
    struct NameTable params;
    const char*      current_func;
    int              label_counter;
};

static void                    Fail                (const char* message, const char* name);
static int                     Generate_Label      (struct BackendContext* ctx);
static size_t                  Count_Params        (const struct Node* node);
static void                    Collect_Functions   (const struct Node* node, struct BackendContext* ctx);
static const struct Function*  Lookup              (const struct Node* node, const struct BackendContext* ctx);
static void                    Validate_Calls      (const struct Node* node, const struct BackendContext* ctx);
static int                     Variable_Address    (struct BackendContext* ctx, const char* name, int create);
static void                    Generate_Args       (const struct Node* node, struct BackendContext* ctx);
static void                    Generate_Params     (const struct Node* node, struct BackendContext* ctx);
static void                    Generate_Expr       (const struct Node* node, struct BackendContext* ctx);
static void                    Generate_Condition  (const struct Node* node, struct BackendContext* ctx, int label_false);
static void                    Generate_Stmt       (const struct Node* node, struct BackendContext* ctx);
static void                    Generate_Functions  (const struct Node* node, struct BackendContext* ctx);
static void                    Run_write           (const struct Node* tree, const char* file_name);


int main (void)
{
    struct Node* tree = NULL;
    char* buffer = NULL;

    if (Upload_Data (&buffer, &tree, "txt/tree.ast") != 0)
        Fail ("Cannot load AST", "txt/tree.ast");

    Graph_Dump (tree, "dot/ast_load.dot", "png/ast_load.png");
    Html_Dump ("html/backend_out.html", "../png/ast_load.png", "Backend.c");

    Run_write (tree, "code/code.asm");

    Tree_Destroy (tree);
    return EXIT_SUCCESS;
}



static void                    Fail                (const char* message, const char* name)
{
    fprintf (stderr, "%s%s%s\n", message, name ? ": " : "", name ? name : "");
    exit (EXIT_FAILURE);
}

static int                     Generate_Label      (struct BackendContext* ctx)
{
    if (ctx->label_counter == INT_MAX)
        Fail ("Too many labels", NULL);

    return ctx->label_counter++;
}

static size_t                  Count_Params        (const struct Node* node)
{
    size_t count = 0;

    for (; node; node = node->right)
    {
        if (node->type != OP || node->val != COMMA || !node->left)
            Fail ("Invalid parameter list", NULL);
        count++;
    }
    return count;
}

static void                    Collect_Functions   (const struct Node* node, struct BackendContext* ctx)
{
    if (!node || node->type != OP)
        return;

    if (node->val == SEQ)
    {
        Collect_Functions (node->left, ctx);
        Collect_Functions (node->right, ctx);
    }
    else if (node->val == FUNC)
    {
        int result = FuncTable_Insert (&ctx->funcs, node->name, Generate_Label (ctx),
                                      Count_Params (node->left));

        if (result == FUNC_TABLE_DUPLICATE)
            Fail ("Duplicate function", node->name);

        if (result != FUNC_TABLE_OK)
            Fail ("Cannot register function", node->name);
    }
}

static const struct Function*  Lookup              (const struct Node* node, const struct BackendContext* ctx)
{
    const struct Function* func = FuncTable_Find (&ctx->funcs, node->name);

    if (!func)
        Fail ("Unknown function", node->name);

    return func;
}

static void                    Validate_Calls      (const struct Node* node, const struct BackendContext* ctx)
{
    if (!node)
        return;

    if (node->type == OP && node->val == CALL)
    {
        const struct Function* func = Lookup (node, ctx);

        size_t count = Count_Params (node->left);

        if (count != func->param_count)
        {
            fprintf (stderr, "Function '%s' expects %zu arguments, got %zu\n",
                    node->name, func->param_count, count);
            exit (EXIT_FAILURE);
        }
    }

    Validate_Calls (node->left, ctx);
    Validate_Calls (node->right, ctx);
}

static int                     Variable_Address    (struct BackendContext* ctx, const char* name, int create)
{
    char key[128] = {0};

    if (ctx->current_func && NameTable_Find (&ctx->params, name) >= 0)
    {
        int len = snprintf (key, sizeof (key), "%s:%s", ctx->current_func, name);

        if (len < 0 || (size_t)len >= sizeof (key))
            Fail ("Parameter name too long", name);

        name = key;
    }

    if (create)
        return NameTable_Insert (&ctx->vars, name);

    return NameTable_Find (&ctx->vars, name);
}

static void                    Generate_Args       (const struct Node* node, struct BackendContext* ctx)
{
    while (node != NULL)
    {
        if (node->type != OP || node->val != COMMA || node->left == NULL)
            Fail ("Invalid argument list", NULL);

        Generate_Expr (node->left, ctx);

        node = node->right;
    }
}

static void                    Generate_Params     (const struct Node* node, struct BackendContext* ctx)
{
    if (node == NULL)
        return;

    if (node->type != OP || node->val != COMMA || !node->left ||
        node->left->type != VAR || !node->left->name)
        Fail ("Invalid parameter list", ctx->current_func);

    const char* name = node->left->name;

    if (NameTable_Find (&ctx->params, name) >= 0)
        Fail ("Duplicate parameter", name);

    if (NameTable_Insert (&ctx->params, name) < 0)
        Fail ("Cannot register parameter", name);

    int addr = Variable_Address (ctx, name, 1);

    if (addr < 0)
        Fail ("Cannot allocate parameter", name);

    Generate_Params (node->right, ctx);

    fprintf (ctx->out, "POPm [%d]\n", addr);
}

static void                    Generate_Expr       (const struct Node* node, struct BackendContext* ctx)
{
    if (!node)
        Fail ("Missing expression", NULL);

    if (node->type == NUM)
    {
        fprintf (ctx->out, "PUSH %.17g\n", node->val);

        return;
    }

    if (node->type == VAR)
    {
        int addr = Variable_Address (ctx, node->name, 0);

        if (addr < 0)
            Fail ("Undefined variable", node->name);

        fprintf (ctx->out, "PUSHm [%d]\n", addr);

        return;
    }

    if (node->type != OP)
        Fail ("Invalid expression", NULL);

    const char* instruction = NULL;

    switch ((int)node->val)
    {
        case ADD: instruction = "ADD"; break;
        case SUB: instruction = "SUB"; break;
        case MUL: instruction = "MUL"; break;
        case DIV: instruction = "DIV"; break;
        case CALL:
            Fail ("Calls in expressions require return values", node->name);
            return;
        default:
            Fail ("Unknown expression", NULL);
            return;
    }

    Generate_Expr (node->left, ctx);
    Generate_Expr (node->right, ctx);

    fprintf (ctx->out, "%s\n", instruction);
}

static void                    Generate_Condition  (const struct Node* node, struct BackendContext* ctx, int label_false)
{
    if (!node || node->type != OP)
        Fail ("Expected comparison", NULL);

    const char* jump = NULL;

    switch ((int)node->val)
    {
        case GT:  jump = "JBE"; break;
        case LT:  jump = "JAE"; break;
        case GE:  jump = "JB";  break;
        case LE:  jump = "JA";  break;
        case EQ:  jump = "JNE"; break;
        case NEQ: jump = "JE";  break;
        default:
            Fail ("Expected comparison", NULL);
            return;
    }

    Generate_Expr (node->left, ctx);
    Generate_Expr (node->right, ctx);

    fprintf (ctx->out, "%s :%d\n", jump, label_false);
}

static void                    Generate_Stmt       (const struct Node* node, struct BackendContext* ctx)
{
    if (!node)
        return;

    if (node->type != OP)
        Fail ("Expected instruction", NULL);

    switch ((int)node->val)
    {
        case FUNC:
            return;

        case SEQ:
            Generate_Stmt (node->left, ctx);

            Generate_Stmt (node->right, ctx);

            return;

        case ASSIGN:
        {
            if (!node->left || node->left->type != VAR)
                Fail ("Expected variable", NULL);
            Generate_Expr (node->right, ctx);

            int addr = Variable_Address (ctx, node->left->name, 1);

            if (addr < 0)
                Fail ("Cannot register variable", node->left->name);

            fprintf (ctx->out, "POPm [%d]\n", addr);

            return;
        }

        case PRINT:
            Generate_Expr (node->left, ctx);

            fprintf (ctx->out, "OUT\n");

            return;

        case CALL:
        {
            const struct Function* func = Lookup (node, ctx);

            Generate_Args (node->left, ctx);

            fprintf (ctx->out, "CALL :%d\n", func->label);

            return;
        }

        case IF:
        {
            int label_false = Generate_Label (ctx);

            const struct Node* body = node->right;
            Generate_Condition (node->left, ctx, label_false);

            if (body && body->type == OP && body->val == ELSE)
            {
                int end = Generate_Label (ctx);
                Generate_Stmt (body->left, ctx);

                fprintf (ctx->out, "JMP :%d\n:%d\n", end, label_false);

                Generate_Stmt (body->right, ctx);

                fprintf (ctx->out, ":%d\n", end);
            }
            else
            {
                Generate_Stmt (body, ctx);

                fprintf (ctx->out, ":%d\n", label_false);
            }
            return;
        }

        case WHILE:
        {
            int start = Generate_Label (ctx);
            int end = Generate_Label (ctx);
            fprintf (ctx->out, ":%d\n", start);
            Generate_Condition (node->left, ctx, end);

            Generate_Stmt (node->right, ctx);

            fprintf (ctx->out, "JMP :%d\n:%d\n", start, end);

            return;
        }

        case RETURN:
            Fail ("treasure is not supported yet", NULL);

            return;
        default:
            Fail ("Unknown instruction", NULL);
    }
}

static void                    Generate_Functions  (const struct Node* node, struct BackendContext* ctx)
{
    if (!node || node->type != OP)
        return;

    if (node->val == SEQ)
    {
        Generate_Functions (node->left, ctx);

        Generate_Functions (node->right, ctx);
    }
    else if (node->val == FUNC)
    {
        const struct Function* func = Lookup (node, ctx);

        if (NameTable_Ctor (&ctx->params, START_SIZE) != 0)
            Fail ("Cannot initialize parameters", node->name);

        ctx->current_func = node->name;

        fprintf (ctx->out, ":%d\n", func->label);

        Generate_Params (node->left, ctx);
        Generate_Stmt (node->right, ctx);

        fprintf (ctx->out, "RET\n");

        NameTable_Dtor (&ctx->params);
        ctx->params = (struct NameTable){0};
        ctx->current_func = NULL;
    }
}

static void                    Run_write           (const struct Node* tree, const char* file_name)
{
    struct BackendContext ctx = {0};

    if (NameTable_Ctor (&ctx.vars, START_SIZE) != 0)
        Fail ("NameTable initialization failed", NULL);

    if (FuncTable_Ctor (&ctx.funcs, 8) != FUNC_TABLE_OK)
        Fail ("FuncTable initialization failed", NULL);

    Collect_Functions (tree, &ctx);
    Validate_Calls (tree, &ctx);
    puts ("Function validation successful");

    ctx.out = tmpfile ();

    if (!ctx.out)
        Fail ("Cannot create temporary file", NULL);

    Generate_Stmt (tree, &ctx);

    fprintf (ctx.out, "HLT\n");

    Generate_Functions (tree, &ctx);

    if (ferror (ctx.out) || fflush (ctx.out) || fseek (ctx.out, 0, SEEK_SET))
        Fail ("Cannot read generated assembly", NULL);

    FILE* target = fopen (file_name, "w");

    if (!target)
        Fail ("Cannot open output", file_name);

    int c;

    while ((c = fgetc (ctx.out)) != EOF)
        if (fputc (c, target) == EOF)
            Fail ("Write failed", file_name);

    if (fclose (target) || ferror (ctx.out))
        Fail ("Assembly output failed", file_name);
    fclose (ctx.out);

    FuncTable_Dtor (&ctx.funcs);
    NameTable_Dtor (&ctx.vars);
}

