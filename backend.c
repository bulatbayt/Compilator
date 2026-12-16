#include <stdio.h>
#include "tree.h"
#include "utils.h"

void Generate_Expr (const struct Node* node, FILE* out);
void Generate_Stmt (const struct Node* node, FILE* out);
void Run_write     (struct Node* Tree_load, const char* file_name);

int main ()
{
    struct Node* Tree_load = NULL;
    char* buffer = NULL;

    Upload_Data (&buffer, &Tree_load, "txt/tree.ast");
    Graph_Dump (Tree_load, "dot/ast_load.dot", "png/ast_load.png");
    Html_Dump ("html/backend_out.html", "../png/ast_load.png", "Backend.c");

    Run_write (&Tree_load, "code/code.asm");

    Tree_Destroy  (Tree_load);
    return 0;
}

void Run_write     (struct Node* Tree_load, const char* file_name)
{
    FILE* asm_code = fopen (file_name, "w");
    if ( asm_code == NULL)
    {
        printf ("Error with open file\n");
        return;
    }
    Generate_Stmt (Tree_load, asm_code);
    fprintf       (asm_code, "HLT\n");
    fclose        (asm_code);
}

void Generate_Expr (const struct Node* node, FILE* out)// Дополнить switch case
{
    if (node == NULL)   return;

    int type = node->type;

    switch (type)
    {
        /*case VAR: 
        {
            fprintf(out, "VAR %s\n" , node->name); 
            break;
        }*/
        case NUM: 
        {
            fprintf(out, "PUSH %.17g\n" , node->val); 
            break;
        }
        case OP: 
        {
            
            if (node->val == ADD)
            {
                Generate_Expr (node->left, out);
                Generate_Expr (node->right, out);
                fprintf (out, "ADD\n");
            }
            else if (node->val == SUB)  
            {
                Generate_Expr (node->left, out);
                Generate_Expr (node->right, out);
                fprintf (out, "SUB\n");
            }
            else if (node->val == MUL)   
            {
                Generate_Expr (node->left, out);
                Generate_Expr (node->right, out);
                fprintf (out, "MUL\n");
            }
            else if (node->val == DIV)   
            {
                Generate_Expr (node->left, out);
                Generate_Expr (node->right, out);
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

void Generate_Stmt (const struct Node* node, FILE* out)
{
    if (node == NULL)
        return;

    if (node->type != OP)
    {
        printf ("Error, expected instruction");
        exit(EXIT_FAILURE);
    }

    if (node->val == SEQ)
    {
        Generate_Stmt(node->left, out);
        Generate_Stmt(node->right, out);
    }
    else if (node->val == PRINT)
    {
        Generate_Expr (node->left, out);
        fprintf (out, "OUT\n");
    }
    else
    {
        printf ("Error, uncorrectly instruction");
        exit(EXIT_FAILURE);
    }
}