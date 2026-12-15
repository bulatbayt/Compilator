#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "tree.h"

static const struct Token* s = NULL;
static int                 p = 0;

struct Node*  GetIf      ();
struct Node*  GetElse    (struct Node* if_body);
struct Node*  GetWhile   ();
struct Node*  GetPrint   ();
struct Node*  GetC       ();
struct Node*  GetG       ();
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
    const char* program   = "pirate (5 != 2) { sail_2 = 3; zoro = 3;} marine { luffy = 2;} sanji = 5;$";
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


    struct Node* tree1 = NULL;
    char* input = NULL; 
    Upload_Data (&input, &tree1, "txt/database.txt");

    int count = 0;
    struct Token* tokens = Lexer_Run (program, &count);
    s = tokens;
    p = 0;

    struct Node* tree = GetG ();
    Graph_Dump (tree, "dot/ast.dot", "png/ast.png");
    Graph_Dump (tree1, "dot/ast_1.dot", "png/ast_1.png");

    FILE* Tree_save = fopen ("txt/Tree_save.ast", "w");
    assert (Tree_save != NULL);

    Save_Tree (tree, Tree_save);

    fclose (Tree_save);
    Tree_Destroy (tree);
    free (tokens);
    free (file_text);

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

struct Node* GetG ()
{
    struct Node* tree = NULL;

    while (s[p].type != T_END)
        tree = Seq_Append (tree, GetS ());

    p++;
    return tree;
}

struct Node* GetS ()
{
    if (s[p].type == T_IF)
        return GetIf ();

    if (s[p].type == T_WHILE)
        return GetWhile ();

    if (s[p].type == T_PRINT)
        return GetPrint ();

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
