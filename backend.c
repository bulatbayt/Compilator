#include <stdio.h>
#include "tree.h"
#include "utils.h"

int main ()
{
    struct Node* Tree_load = NULL;
    char* buffer = NULL;

    Upload_Data (&buffer, &Tree_load, "txt/tree.ast");
    Graph_Dump (Tree_load, "dot/ast_load.dot", "png/ast_load.png");
    Html_Dump ("html/backend_out.html", "../png/ast_load.png", "Backend.c");

    Tree_Destroy (Tree_load);

    return 0;
}
