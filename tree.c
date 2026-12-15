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
            case SEQ: op_name   = "SEQ (;)";     color = "#E6E6FA"; break;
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
