#include <stdio.h>
#include "tree.h"
#include "utils.h"

void Generate_Expr (const struct Node* node, FILE* out);
void Run_write     (struct Node** Tree_load, const char* file_name);

int main ()
{
    struct Node* Tree_load = NULL;
    char* buffer = NULL;

    Upload_Data (&buffer, &Tree_load, "txt/tree.ast");
    Graph_Dump (Tree_load, "dot/ast_load.dot", "png/ast_load.png");
    Html_Dump ("html/backend_out.html", "../png/ast_load.png", "Backend.c");

    Run_write (&Tree_load, "code/code.asm");

    return 0;
}

void Run_write     (struct Node** Tree_load, const char* file_name)
{
    FILE* asm_code = fopen (file_name, "w");
    Generate_Expr (*Tree_load, asm_code);
    fprintf       (asm_code, "HLT\n");
    Tree_Destroy  (*Tree_load);
    fclose        (asm_code);
}

void Generate_Expr (const struct Node* node, FILE* out)
{
    if (node == NULL)   return;

    int type = node->type;

    switch (type)
    {
        case VAR: 
        {
            fprintf(out, "VAR %s\n" , node->name); 
            break;
        }
        case NUM: 
        {
            fprintf(out, "PUSH %lg\n" , node->val); 
            break;
        }
        case OP: 
        {
            Generate_Expr (node->left, out);
            Generate_Expr (node->right, out);
            if (node->val == ADD) fprintf (out, "ADD\n");
            else if (node->val == SUB)   fprintf (out, "SUB\n");
            else if (node->val == MUL)   fprintf (out, "MUL\n");
            else if (node->val == DIV)   fprintf (out, "DIV\n");
            else if (node->val == PRINT) fprintf (out, "OUT\n");
            
            break;
        }
    }
    
}
