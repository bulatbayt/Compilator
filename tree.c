#include "tree.h"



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

struct Node*         New_var ( const char* name)
{
    struct Node* node = (struct Node*) calloc (1, sizeof (struct Node));
    assert (node != NULL);

    node->type  = VAR;
    node->name  = strdup (name);
    assert (node->name != NULL);

    return node;
}

void                  Tree_Destroy            (struct Node* node)
{
    if (node == NULL)
        return;

    Tree_Destroy (node->left);
    Tree_Destroy (node->right);
    free(node->name);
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
        fprintf (out, "  N%p [label = \"{ VAR | %s }\", fillcolor = \"#98FB98\"];\n",
                (void*)node, node->name);
    }
    else if (node->type == OP)
    {
        const char* op_name = " ";
        const char* color   = "#FFB6C1";
        switch ((int)node->val)
        {
            case ADD: op_name   = "ADD (+)";     color = "#FFD700"; break;
            case SUB: op_name   = "SUB (-)";     color = "#FFD700"; break;
            case MUL: op_name   = "MUL (*)";     color = "#FFD700"; break;
            case DIV: op_name   = "DIV (/)";     color = "#FFD700"; break;
            case ASSIGN: op_name = "ASSIGN (=)"; color = "#FFDEAD"; break;
            case SEQ: op_name   = "SEQ (V)";     color = "#E6E6FA"; break;
            case EQ: op_name    = "EQ (==)";     color = "#E6E6FA"; break;
            case NEQ: op_name   = "NEQ (!=)";    color = "#E6E6FA"; break;
            case LT: op_name = "LT (\\<)";  color = "#E6E6FA"; break;
            case GT: op_name = "GT (\\>)";  color = "#E6E6FA"; break;
            case LE: op_name = "LE (\\<=)"; color = "#E6E6FA"; break;
            case GE: op_name = "GE (\\>=)"; color = "#E6E6FA"; break;
            case IF: op_name    = "IF ";         color = "#e11496"; break;
            case ELSE: op_name  = "ELSE ";       color = "#e11496"; break;
            case WHILE: op_name = "WHILE ";      color = "#5b5be4"; break;
            case PRINT: op_name = "PRINT ";      color = "#ca7900"; break;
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

void                  Save_Tree               (struct Node* node, FILE* file_save)
{
    if (node == NULL) 
    {
        fprintf(file_save, "( ) ");
        return;
    }

    int type = node->type;

    switch (type)
    {
        case VAR: fprintf(file_save, "( VAR %s " , node->name); break;
        case NUM: fprintf(file_save, "( NUM %lg ", node->val);  break;
        case OP:  fprintf(file_save, "( OP  %lg ", node->val);  break;
    }


    Save_Tree(node->left, file_save);
    Save_Tree(node->right, file_save);
    
    fprintf(file_save, ") ");

}

void                  Upload_Data             (char** buffer, struct Node** Tree_1, const char* database)
{
    int size = ReadFromFile (database, buffer);

    if (size > 0 && *buffer != NULL)
    {
        char* ptr = *buffer;
        *Tree_1 = Load_Tree_From_Buffer(&ptr);
        free(*buffer);
    }

}

int                   ReadFromFile            (const char* name_file, char** buffer)
{
    FILE* data_info = fopen(name_file, "r");

    if (data_info == NULL)
    {
        return -1; 
    }

    int file_dis = fileno(data_info);
    struct stat stat_file;
    fstat(file_dis, &stat_file);
    size_t size_file = stat_file.st_size;

    *buffer = (char*) calloc(size_file + 1, sizeof(char)); 
    fread(*buffer, sizeof(char), size_file, data_info); 
    
    fclose(data_info);

    return (int)size_file;
}

struct Node*   Load_Tree_From_Buffer   (char** ptr)
{
    while (**ptr == ' ' || **ptr == '\n') 
        (*ptr)++;

    if (**ptr == '\0') 
        return NULL;

    if (**ptr == '(') 
    {
        (*ptr)++;
        while (**ptr == ' ' || **ptr == '\n') 
            (*ptr)++;

        if (**ptr == ')') 
        {
            (*ptr)++;
            return NULL; 
        }

        char buffer[1024] = {0};
        int i = 0;

        while (**ptr != '(' && **ptr != ')' && **ptr != '\0' && i < 1023) 
        {
            buffer[i++] = **ptr;
            (*ptr)++;
        }
        buffer[i] = '\0';

        while (i > 0 && (buffer[i-1] == ' ' || buffer[i-1] == '\n')) 
        {
            buffer[i-1] = '\0';
            i--;
        }

        char name[32] = { };
        char val[32] = { } ;
        if (sscanf (buffer, "%31s %31s", name, val) != 2 )
        {
            printf ("Expected 2 value: name of type and value");
        }
        double figure = strtod (val, NULL);
        //double val = strtod (buffer, NULL);
        
        struct Node* node = NULL;

        if      ( strcmp (name, "NUM") == 0) node = New_Node  (NUM, figure, NULL, NULL);
        else if ( strcmp (name, "VAR") == 0) node = New_var   (val);
        else if ( strcmp (name, "OP")  == 0)  node = New_Node (OP, figure, NULL, NULL);
        
        //node = Add(parrent, buffer, main_tree, choise);   

        while (**ptr == ' ') 
            (*ptr)++;

        node->left  = Load_Tree_From_Buffer(ptr);
        node->right = Load_Tree_From_Buffer(ptr);

        while (**ptr == ' ' || **ptr == '\n') 
            (*ptr)++;

        if (**ptr == ')') 
            (*ptr)++;
    
        return node;
    }

    return NULL;
}
/*struct Node*   Tree_Constructor        (struct Node* parrent_tree, elem_t data)
{

    struct Node* point_tree = (struct Tree_Node_t*) calloc (1, sizeof(struct Node));
    
    size_t len = strlen (data);
    point_tree->data = (char*) calloc (len + 1, sizeof(char)); 
    strcpy (point_tree->data, data);

    main_tree->last = point_tree;
    main_tree->number_nodes++;

    return point_tree;
}*/

void                  SkipSpace               (char **ptr)
{
    while (isspace((unsigned char)**ptr))
        (*ptr)++;
}
