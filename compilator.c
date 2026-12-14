#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

static const struct Token* s = NULL;   // массив токенов (раньше это была строка)
static int p = 0;                      // номер текущего токена

struct Node*  GetG (const struct Token* tokens);
struct Node*  GetE ();
struct Node*  GetT ();
struct Node*  GetP ();
struct Node*  GetN ();
void SyntaxError ();

struct Node
{
    int type;
    double val;
    struct Node* left;
    struct Node* right;
};

enum Operation_t
{
    ADD = 1,
    SUB = 2,
    MUL = 3,
    DIV = 4,
};

enum NodeType
{
    NUM = 1,
    VAR = 2,
    OP  = 3
};

struct Node           *New_Node               (int type, double val, struct Node *left, struct Node *right);
void                  Tree_Destroy            (struct Node* node);
void                  Graph_Dump              (const struct Node* root, const char* dot_file, const char* png_file);
void                  Run_Draw                (const struct Node* node, FILE* out);

int main (int argc, char* argv[])
{
    const char* program = "10 + 2 + 3* (5+2 +3) /2$";

    int count = 0;
    struct Token* tokens = Lexer_Run (program, &count);


    struct Node* tree = GetG (tokens);
    Graph_Dump (tree, "dot/ast.dot", "png/ast.png");  
    Tree_Destroy (tree);
    free (tokens);
    return 0;
}

struct Node* GetG (const struct Token* tokens)
{
    s = tokens;
    p = 0;

    struct Node* Tree = GetE ();

    if (s[p].type != T_END)
        SyntaxError ();

    p++;
    return Tree;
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
        {
            val = New_Node (OP, MUL, val, val2);
        }
        else
        {
            val = New_Node (OP, DIV, val, val2);
        }
    }

    return val;
}

struct Node* GetP ()
{
    struct Node* Tree = NULL;

    if (s[p].type == T_LPAR)
    {
        p++;
        Tree = GetE ();

        if (s[p].type != T_RPAR)
            SyntaxError ();

        p++;
        return Tree;
    }

    if (s[p].type == T_MINUS)
    {
       p++;
        struct Node* zero    = New_Node (NUM, 0, NULL, NULL);
        struct Node* operand = GetP ();
        return New_Node (OP, SUB, zero, operand);
    }
    else 
        return GetN ();
}

struct Node* GetN ()
{
    if (s[p].type != T_NUM)
        SyntaxError ();

    struct Node* Tree = New_Node(NUM, s[p].value, NULL, NULL);
    p++;

    return Tree;
}

void SyntaxError ()
{
    printf ("Syntax Error at pos %d\n", s[p].pos);
    exit (1);
}

struct Node*          New_Node                (int type, double val, struct Node* left, struct Node* right)
{
    struct Node* node = (struct Node*) calloc (1, sizeof (struct Node));
    assert (node != NULL);

    node->type  = type;
    node->val   = val;
    node->left  = left;
    node->right = right;

    return node;
}

void                  Tree_Destroy            (struct Node* node)
{
    if (node == NULL)
        return;

    Tree_Destroy (node->left);
    Tree_Destroy (node->right);
    free (node);
}

void                  Graph_Dump              (const struct Node* root, const char* dot_file, const char* png_file)
{
    if (root == NULL)
        return;

    FILE* out = fopen (dot_file, "w");
    if (out == NULL)
        return;

    fprintf (out, "digraph G {\n");
    fprintf (out, "  rankdir = TB;\n");
    fprintf (out, "  node [shape = Mrecord, style = filled, fontname = \"Arial\"];\n\n");

    Run_Draw (root, out);

    fprintf (out, "}\n");
    fclose (out);

    char cmd[256] = { 0 };
    snprintf (cmd, sizeof (cmd), "dot -Tpng %s -o %s", dot_file, png_file);
    system   (cmd);

}

void                  Run_Draw                (const struct Node* node, FILE* out)
{
    if (node == NULL)
        return;

    if (node->type == NUM)
    {
        fprintf (out, "  N%p [label = \"{ NUM | %lg }\", fillcolor = \"#C0E0FF\"];\n",
                (void*)node, node->val);
    }
    else if (node->type == VAR)
    {
        const char* color = "#FFE4B5";

        if ((char)node->val == 'x')
        {
            color = "#98FB98";
        }

        fprintf (out, "  N%p [label = \"{ VAR | %c }\", fillcolor = \"%s\"];\n",
                (void*)node, (char)node->val, color);
    }
    else if (node->type == OP)
    {
        const char* op_name = " ";
        const char* color   = "#FFB6C1";
        switch ((int)node->val)
        {
            case ADD: op_name = "ADD (+)"; color = "#FFD700"; break;
            case SUB: op_name = "SUB (-)"; color = "#FFA07A"; break;
            case MUL: op_name = "MUL (*)"; color = "#DDA0DD"; break;
            case DIV: op_name = "DIV (/)"; color = "#87CEFA"; break;
        }
        fprintf (out, "  N%p [label = \"{ OP | %s }\", fillcolor = \"%s\"];\n",
                (void*)node, op_name, color);
    }

    if (node->left != NULL)
    {
        fprintf (out, "  N%p -> N%p [dir=both; color = \"#00bc7e\"; arrowsize = 0.7];\n", (void*)node, (void*)node->left);
        Run_Draw (node->left, out);
    }

    if (node->right != NULL)
    {
        fprintf (out, "  N%p -> N%p [dir=both; color = \"#05875c\"; arrowsize = 0.7];\n", (void*)node, (void*)node->right);
        Run_Draw (node->right, out);
    }
}
