#include <stdio.h>
#include "tree.h"
#include "utils.h"
#include "name_table.h"

void Generate_Expr (const struct Node* node, FILE* out, struct NameTable* table);
void Generate_Stmt (const struct Node* node, FILE* out, struct NameTable* table);
void Run_write     (struct Node* Tree_load, const char* file_name, struct NameTable* table);

int main ()
{
    struct Node* Tree_load = NULL;
    char* buffer = NULL;
    struct NameTable table = { };


    Upload_Data (&buffer, &Tree_load, "txt/tree.ast");
    Graph_Dump (Tree_load, "dot/ast_load.dot", "png/ast_load.png");
    Html_Dump ("html/backend_out.html", "../png/ast_load.png", "Backend.c");


    if (NameTable_Ctor(&table, START_SIZE) != 0)
    {
        fprintf(stderr, "NameTable initialization failed\n");
        Tree_Destroy(Tree_load);
        return EXIT_FAILURE;
    }
    Run_write (Tree_load, "code/code.asm", &table);

    //assert (table != NULL);
    NameTable_Dtor(&table);
    Tree_Destroy  (Tree_load);
    return 0;
}

void Run_write     (struct Node* Tree_load, const char* file_name,  struct NameTable* table)
{
    FILE* asm_code = fopen (file_name, "w");
    if ( asm_code == NULL)
    {
        printf ("Error with open file\n");
        return;
    }


    Generate_Stmt (Tree_load, asm_code, table);
    fprintf       (asm_code, "HLT\n");
    fclose        (asm_code);
}

void Generate_Expr (const struct Node* node, FILE* out, struct NameTable* table)// Дополнить switch case
{
    if (node == NULL)   return;

    int type = node->type;

    switch (type)
    {
        case VAR: 
        {
            int address = NameTable_Find (table, node->name);
            if (address == -1) 
            {    
                fprintf(stderr, "Undefined variable: %s\n", node->name);
                exit(EXIT_FAILURE);
            }

            fprintf(out, "PUSHm [%d]\n" , address); 
            break;
        }
        case NUM: 
        {
            fprintf(out, "PUSH %.17g\n" , node->val); 
            break;
        }
        case OP: 
        {
            
            if (node->val == ADD)
            {
                Generate_Expr (node->left, out, table);
                Generate_Expr (node->right, out, table);
                fprintf (out, "ADD\n");
            }
            else if (node->val == SUB)  
            {
                Generate_Expr (node->left, out, table);
                Generate_Expr (node->right, out, table);
                fprintf (out, "SUB\n");
            }
            else if (node->val == MUL)   
            {
                Generate_Expr (node->left, out, table);
                Generate_Expr (node->right, out, table);
                fprintf (out, "MUL\n");
            }
            else if (node->val == DIV)   
            {
                Generate_Expr (node->left, out, table);
                Generate_Expr (node->right, out, table);
                fprintf (out, "DIV\n");
            }
           
            break;
        }

        default:
        {
            printf ("Error, uncorrectly expression");
            exit(EXIT_FAILURE);    
        }
    }
}

void Generate_Stmt (const struct Node* node, FILE* out, struct NameTable* table)
{
    if (node == NULL)
        return;

    if (node->type != OP)
    {
        printf ("Error, expected instruction");
        exit(EXIT_FAILURE);
    }

    if (node->val == ASSIGN)
    {
        Generate_Expr(node->right, out, table);

        int address = NameTable_Insert(table, node->left->name);

        if (address == -1)
            exit(EXIT_FAILURE);

        fprintf(out, "POPm [%d]\n", address);
    }

    else if (node->val == SEQ)
    {
        Generate_Stmt(node->left, out, table);
        Generate_Stmt(node->right, out, table);
    }
    else if (node->val == PRINT)
    {
        Generate_Expr (node->left, out, table);
        fprintf (out, "OUT\n");
    }
    else
    {
        printf ("Error, uncorrectly instruction");
        exit(EXIT_FAILURE);
    }
}