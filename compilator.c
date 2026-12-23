#include <stdio.h>
#include <stdlib.h>

#include "utils.h"
#include "lexer.h"
#include "tree.h"


static const struct Token* s = NULL;
static int                 p = 0;

struct Node*  GetIf      ();
struct Node*  GetElse    (struct Node* if_body);
struct Node*  GetWhile   ();
struct Node*  GetPrint   ();
struct Node*  GetC       ();
struct Node* GetG        (const struct Token* tokens);
struct Node*  GetS       ();
struct Node*  GetBlock   ();
struct Node*  GetAssign  ();
struct Node*  GetE       ();
struct Node*  GetT       ();
struct Node*  GetP       ();
struct Node*  GetV       ();
struct Node*  GetN       ();
struct Node*  Seq_Append (struct Node* chain, struct Node* stmt);

void  Require     (int type, const char* expected);
void  SyntaxError (const char* expected);

struct Node* GetParams  ();
struct Node* GetFunc    ();

struct Node* GetReturn  ();

struct Node* GetArgs    ();

struct Node* GetCall    ();


int main(void)
{
    char* program_code = NULL;
    ReadFromFile("code/code.txt", &program_code);

    if (program_code == NULL)
        return EXIT_FAILURE;

    int count = 0;
    struct Token* tokens = Lexer_Run(program_code, &count);

    struct Node* tree = GetG(tokens);

    Graph_Dump(tree, "dot/ast.dot", "png/ast.png");

    FILE* tree_save = fopen("txt/tree.ast", "w");

    if (tree_save == NULL)
    {
        fprintf(stderr, "Cannot open tree.ast\n");
        Tree_Destroy(tree);
        free(tokens);
        free(program_code);
        return EXIT_FAILURE;
    }

    Save_Tree(tree, tree_save);
    fclose(tree_save);

    struct Node* tree_load = NULL;
    char* buffer = NULL;

    if (Upload_Data(&buffer, &tree_load, "txt/tree.ast") != 0)
    {
        fprintf(stderr, "Cannot load tree.ast\n");
        Tree_Destroy(tree);
        free(tokens);
        free(program_code);
        return EXIT_FAILURE;
    }

    Graph_Dump(tree_load, "dot/ast_load.dot", "png/ast_load.png");
    Html_Dump ("html/fronted_out.html","../png/ast_load.png", "Fronted");

    Run_Compare(tree, tree_load);

    Tree_Destroy(tree);
    Tree_Destroy(tree_load);
    free(tokens);
    free(program_code);

    return 0;
}


struct Node*  GetIf    ()
{
    Require (T_IF, "'pirate'");
    struct Node* val1 = NULL;
    struct Node* val2 = NULL;
    Require (T_LPAR, "'('");
    val1 = GetC ();
    Require (T_RPAR, "')'");
    val2 = GetBlock ();
    if (s[p].type == T_ELSE)
    {
        return New_Node (OP, IF, val1, GetElse (val2));
    }
    return New_Node (OP, IF, val1, val2);

}

struct Node*  GetElse    (struct Node* if_body)
{
    Require (T_ELSE, "'marine'");
    struct Node* else_body = NULL;
    else_body = GetBlock ();
    return New_Node (OP, ELSE, if_body, else_body);
}

struct Node*  GetWhile ()
{
    Require (T_WHILE, "'sail");
    struct Node* val1 = NULL;
    struct Node* val2 = NULL;
    Require (T_LPAR, "'('");
    val1 = GetC ();
    Require (T_RPAR, "')'");
    val2 = GetBlock ();
    return New_Node (OP, WHILE, val1, val2);
}

struct Node*  GetPrint   ()
{
    Require (T_PRINT, "'shout");
    Require (T_LPAR, "'('");
    struct Node* text = GetE ();
    Require (T_RPAR, "')'");
    Require (T_SEMI, "';'");
    return New_Node (OP, PRINT, text, NULL);
}

struct Node* GetC ()
{

    struct Node* val1 = GetE();
    if (s[p].type == T_EQ  ||
        s[p].type == T_NEQ ||
        s[p].type == T_LT  ||
        s[p].type == T_GT  ||
        s[p].type == T_LE  ||
        s[p].type == T_GE)
    {
        int type = s[p].type;
        p++;
        struct Node* val2 = GetE();
        switch (type)
        {
            case T_EQ:     return New_Node (OP, EQ, val1, val2);    break;
            case T_NEQ:    return New_Node (OP, NEQ, val1, val2);   break;
            case T_LT:     return New_Node (OP, LT, val1, val2);    break;
            case T_GT:     return New_Node (OP, GT, val1, val2);    break;
            case T_LE:     return New_Node (OP, LE, val1, val2);    break;
            case T_GE:     return New_Node (OP, GE, val1, val2);    break;
            default: SyntaxError("Expected other opperation");
        }
    }

    return val1;
}

struct Node* GetG(const struct Token* tokens)
{
    s = tokens;
    p = 0;

    struct Node* tree = NULL;

    while (s[p].type != T_END)
    {
        if (s[p].type == T_FUNC)
            tree = Seq_Append(tree, GetFunc());
        else
            tree = Seq_Append(tree, GetS());
    }

    p++;
    return tree;
}

struct Node* GetS(void)
{
    if (s[p].type == T_IF)
        return GetIf();

    if (s[p].type == T_WHILE)
        return GetWhile();

    if (s[p].type == T_PRINT)
        return GetPrint();

    if (s[p].type == T_LBRACE)
        return GetBlock();

    if (s[p].type == T_RETURN)
        return GetReturn();

    if (s[p].type == T_ID && s[p + 1].type == T_LPAR)
    {
        struct Node* call = GetCall();

        Require(T_SEMI, "';'");

        return call;
    }

    return GetAssign();
}

struct Node* GetBlock ()
{
    Require (T_LBRACE, "'{'");

    struct Node* block = NULL;

    while (s[p].type != T_RBRACE)
    {
        if (s[p].type == T_END)
            SyntaxError ("'}'");

        block = Seq_Append (block, GetS ());
    }

    p++;
    return block;
}

struct Node* GetAssign ()
{
    struct Node* var = GetV ();

    Require (T_ASSIGN, "'='");
    struct Node* expr = GetE ();
    Require (T_SEMI, "';'");

    return New_Node (OP, ASSIGN, var, expr);
}

struct Node* GetE ()
{
    struct Node* val = GetT ();

    while (s[p].type == T_PLUS || s[p].type == T_MINUS)
    {
        int op = s[p].type;
        p++;
        struct Node* val2 = GetT ();

        if (op == T_PLUS)
            val = New_Node (OP, ADD, val, val2);
        else
            val = New_Node (OP, SUB, val, val2);
    }

    return val;
}

struct Node* GetT ()
{
    struct Node* val = GetP ();

    while (s[p].type == T_MUL || s[p].type == T_DIV)
    {
        int op = s[p].type;
        p++;
        struct Node* val2 = GetP ();

        if (op == T_MUL)
            val = New_Node (OP, MUL, val, val2);
        else
            val = New_Node (OP, DIV, val, val2);
    }

    return val;
}

struct Node* GetP(void)
{
    if (s[p].type == T_LPAR)
    {
        p++;
        struct Node* val = GetE();

        Require(T_RPAR, "')'");

        return val;
    }

    if (s[p].type == T_MINUS)
    {
        p++;

        struct Node* zero    = New_Node(NUM, 0, NULL, NULL);
        struct Node* operand = GetP();

        return New_Node(OP, SUB, zero, operand);
    }

    if (s[p].type == T_ID)
    {
        if (s[p + 1].type == T_LPAR)
            return GetCall();

        return GetV();
    }

    return GetN();
}

struct Node* GetV ()
{
    if (s[p].type != T_ID)
        SyntaxError ("variable name");

    struct Node* node = New_var (s[p].name);
    p++;

    return node;
}

struct Node* GetN ()
{
    if (s[p].type != T_NUM)
        SyntaxError ("number, variable or '('");

    struct Node* node = New_Node (NUM, s[p].value, NULL, NULL);
    p++;

    return node;
}

struct Node* Seq_Append (struct Node* chain, struct Node* stmt)
{
    if (stmt == NULL)
        return chain;

    if (chain == NULL)
        return stmt;

    return New_Node (OP, SEQ, chain, stmt);
}

void Require (int type, const char* expected)
{
    if (s[p].type != type)
        SyntaxError (expected);

    p++;
}

void SyntaxError (const char* expected)
{
    printf ("Syntax Error at pos %d: expected %s\n", s[p].pos, expected);
    exit (1);
}


struct Node* GetParams()
{
    struct Node* var  = GetV();
    struct Node* next = NULL;

    if (s[p].type == T_COMMA)
    {
        p++;
        next = GetParams();
    }

    return New_Node(OP, COMMA, var, next);
}

struct Node* GetFunc(void)
{
    Require(T_FUNC, "'crew'");

    if (s[p].type != T_ID)
        SyntaxError("function name");

    const char* name = s[p].name;
    p++;

    Require(T_LPAR, "'('");

    struct Node* params = NULL;

    if (s[p].type != T_RPAR)
        params = GetParams();

    Require(T_RPAR, "')'");

    struct Node* body = GetBlock();

    return New_Named_Op(FUNC, name, params, body);
}

struct Node* GetReturn()
{
    Require (T_RETURN, "Return");

    struct Node* expr = GetE ();

    Require (T_SEMI, "';'");

    return New_Node (OP, RETURN, expr, NULL);

}

struct Node* GetArgs()
{
    struct Node* expr = GetE();
    struct Node* next = NULL;

    if (s[p].type == T_COMMA)
    {
        p++;
        next = GetArgs();
    }

    return New_Node(OP, COMMA, expr, next);
}

struct Node* GetCall(void)
{
    if (s[p].type != T_ID)
        SyntaxError("function name");

    const char* name = s[p].name;
    p++;

    Require(T_LPAR, "'('");

    struct Node* args = NULL;

    if (s[p].type != T_RPAR)
        args = GetArgs();

    Require(T_RPAR, "')'");

    return New_Named_Op(CALL, name, args, NULL);
}