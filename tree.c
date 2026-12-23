#include "tree.h"
#include "utils.h"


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

void Tree_Destroy(struct Node* node)
{
    if (node == NULL)
        return;

    Tree_Destroy(node->left);
    Tree_Destroy(node->right);

    free(node->name);
    free(node);
}

void Html_Dump (const char* html_file, const char* img1,const char* program_name)
{
    assert (html_file != NULL);

    FILE* html = fopen (html_file, "w");
    if (html == NULL)
        return;

    fprintf (html, "<body style=\"background-color: #2d1f45a5; color: #ff0000; font-family: Arial, sans-serif;\">\n");

    fprintf (html, "<p style=\"text-align: center; color: white; font-size: 30px;\"><b>%s Dump</b></p>\n", program_name);

    if (img1 != NULL)
    {
        fprintf (html, "<div align=\"center\" style=\"margin-bottom: 20px;\"><img src=\"../png/FRKT_logo.png\" width=\"400\" height=\"200\"></div>\n");

        fprintf (html, "<div style=\"display: flex; justify-content: center; align-items: flex-start; gap: 20px;\">\n");

        fprintf (html, "  <div style=\"display: flex; flex-direction: column; gap: 20px;\">\n");
        fprintf (html, "    <div>\n");
        fprintf (html, "      <p style=\"margin: 0 0 8px 0; font-size: 18px; color: #ffffff;\"><b>Дерево %s</b></p>\n", program_name);
        fprintf (html, "      <img src=\"%s\" width=\"600\" height=\"600\" style=\"border: 1px solid #555;\">\n", img1);
        fprintf (html, "    </div>\n");

        fprintf (html, "</div>\n");
    }
    fprintf (html, "</body>\n");
    fclose (html);

    char cmd[256] = { 0 };
    snprintf (cmd, sizeof (cmd), "start %s", html_file);
    system   (cmd);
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
        char buffer[128];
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
            case RETURN: op_name = "RETURN";      color = "#ca7900"; break;
            case FUNC:
            {
                snprintf(buffer, sizeof(buffer), "FUNC (%s)", node->name);
                op_name = buffer;
                color = "#FF8C00";
                break;
            }

            case CALL:
            {
                snprintf(buffer, sizeof(buffer), "CALL (%s)", node->name);
                op_name = buffer;
                color = "#87CEFA";
                break;
            }
            case COMMA:  op_name = "COMMA (,)"; color = "#DDA0DD"; break;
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

void Save_Tree(struct Node* node, FILE* file_save)
{
    if (node == NULL)
    {
        fprintf(file_save, "( ) ");
        return;
    }

    switch (node->type)
    {
        case VAR:
            fprintf(file_save, "( VAR %s ", node->name);
            break;

        case NUM:
            fprintf(file_save, "( NUM %.17g ", node->val);
            break;

        case OP:
        {
            if (node->val == FUNC)
                fprintf(file_save, "( FUNC %s ", node->name);

            else if (node->val == CALL)
                fprintf(file_save, "( CALL %s ", node->name);

            else
                fprintf(file_save, "( OP %d ", (int)node->val);

            break;
        }
    }

    Save_Tree(node->left, file_save);
    Save_Tree(node->right, file_save);

    fprintf(file_save, ") ");
}

int                  Upload_Data             (char** buffer, struct Node** Tree_1, const char* database)
{
    int size = ReadFromFile (database, buffer);

    if (size > 0 && *buffer != NULL)
    {
        char* ptr = *buffer;
        *Tree_1 = Load_Tree_From_Buffer(&ptr);
        free(*buffer);
        return 0;
    }
    else
        return 1;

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
        char val[64] = { } ;
        if (sscanf (buffer, "%31s %63s", name, val) != 2 )
        {
            printf ("Expected 2 value: name of type and value");
        }
        double figure = strtod (val, NULL);
        //double val = strtod (buffer, NULL);

        struct Node* node = NULL;

        if      ( strcmp (name, "NUM") == 0) node = New_Node  (NUM, figure, NULL, NULL);
        else if ( strcmp (name, "VAR") == 0) node = New_var   (val);
        else if ( strcmp (name, "OP")  == 0) node = New_Node (OP, figure, NULL, NULL);
        else if ( strcmp (name, "FUNC") == 0) node = New_Named_Op (FUNC, val, NULL, NULL);
        else if ( strcmp (name, "CALL") == 0) node = New_Named_Op (CALL, val, NULL, NULL);


        else
        {
            fprintf(stderr, "Unknown node type: %s\n", name);
            exit(EXIT_FAILURE);
        }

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

void                  Run_Compare             (struct Node* tree1, struct Node* tree2)
{
    int compare = Compare_Tree (tree1, tree2);
    if ( compare == 0) printf ("Success: Trees are equal\n");
    else               printf ("Bad: Trees aren't equal\n");
}

int Compare_Tree(const struct Node* tree1, const struct Node* tree2)
{
    if (tree1 == NULL && tree2 == NULL)
        return 0;

    if (tree1 == NULL || tree2 == NULL)
        return 1;

    if (tree1->type != tree2->type)
        return 1;

    if (tree1->type == NUM && fabs(tree1->val - tree2->val) >= 1e-9)
        return 1;

    if (tree1->type == OP && tree1->val != tree2->val)
        return 1;

    if ((tree1->name == NULL) != (tree2->name == NULL))
        return 1;

    if (tree1->name != NULL && strcmp(tree1->name, tree2->name) != 0)
        return 1;

    if (Compare_Tree(tree1->left, tree2->left) != 0)
        return 1;

    if (Compare_Tree(tree1->right, tree2->right) != 0)
        return 1;

    return 0;
}


struct Node* New_Named_Op (int op, const char* name,
                           struct Node* left, struct Node* right)
{
    char* new_name = calloc(strlen(name) + 1, sizeof(char));

    if (new_name == NULL)
    {
        fprintf(stderr, "Memory allocation failed in New_Named_Op\n");
        exit(EXIT_FAILURE);
    }

    strcpy(new_name, name);

    struct Node* node = New_Node(OP, op, left, right);
    node->name = new_name;

    return node;
}