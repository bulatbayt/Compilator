#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "tree.h"

const struct Token* s = NULL;
int                 p = 0;

struct Node*  GetG       (const struct Token* tokens);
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
char* Read_File   (const char* filename);

int main (int argc, char* argv[])
{
    const char* program   = "x = 10 + 5*2;$";
    char*       file_text = NULL;

    if (argc > 1)
    {
        file_text = Read_File (argv[1]);
        if (file_text == NULL)
        {
            printf ("Cannot read file '%s'\n", argv[1]);
            return 1;
        }
        program = file_text;
    }

    int count = 0;
    struct Token* tokens = Lexer_Run (program, &count);

    struct Node* tree = GetG (tokens);
    Graph_Dump (tree, "dot/ast.dot", "png/ast.png");

    Tree_Destroy (tree);
    free (tokens);
    free (file_text);

    return 0;
}

struct Node* GetG (const struct Token* tokens)
{
    s = tokens;
    p = 0;

    struct Node* tree = NULL;

    while (s[p].type != T_END)
        tree = Seq_Append (tree, GetS ());

    p++;
    return tree;
}

struct Node* GetS ()
{
    if (s[p].type == T_LBRACE)
        return GetBlock ();

    return GetAssign ();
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

struct Node* GetP ()
{
    if (s[p].type == T_LPAR)
    {
        p++;
        struct Node* val = GetE ();

        if (s[p].type != T_RPAR)
            SyntaxError ("')'");

        p++;
        return val;
    }

    if (s[p].type == T_MINUS)
    {
        p++;
        struct Node* zero    = New_Node (NUM, 0, NULL, NULL);
        struct Node* operand = GetP ();

        return New_Node (OP, SUB, zero, operand);
    }

    if (s[p].type == T_ID)
        return GetV ();

    return GetN ();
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

char* Read_File (const char* filename)
{
    FILE* file = fopen (filename, "rb");
    if (file == NULL)
        return NULL;

    fseek (file, 0, SEEK_END);
    long size = ftell (file);
    fseek (file, 0, SEEK_SET);

    if (size < 0)
    {
        fclose (file);
        return NULL;
    }

    char* buffer = (char*) calloc ((size_t) size + 1, sizeof (char));
    if (buffer == NULL)
    {
        fclose (file);
        return NULL;
    }

    size_t got = fread (buffer, sizeof (char), (size_t) size, file);
    buffer[got] = '\0';

    fclose (file);
    return buffer;
}
