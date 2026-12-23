#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <math.h>


struct Node
{
    int type;
    double val;
    char* name;
    struct Node* left;
    struct Node* right;
};

enum OpCode
{
    ADD = 1,
    SUB = 2,
    MUL = 3,
    DIV = 4,
    ASSIGN,
    SEQ,
    EQ,
    NEQ,
    LT,
    GT,
    LE,
    GE,
    IF,
    ELSE,
    WHILE,
    PRINT,
    FUNC,
    RETURN,
    COMMA,
    CALL
};

enum NodeType
{
    NUM = 1,
    VAR = 2,
    OP  = 3
};

struct Node           *New_Node               (int type, double val, struct Node *left, struct Node *right);
void                  Tree_Destroy            (struct Node* node);
struct Node*          New_var                 ( const char* name);


void                  Graph_Dump              (const struct Node* root, const char* dot_file, const char* png_file);
void                  Run_Draw                (const struct Node* node, FILE* out);
void                  Html_Dump               (const char* html_file, const char* img1,const char* program_name);


void                  Save_Tree               (struct Node* node, FILE* file_save);
struct Node*          Load_Tree_From_Buffer   (char** ptr);
int                   Upload_Data             (char** buffer, struct Node** Tree_1, const char* database);


void                  Run_Compare             (struct Node* tree1, struct Node* tree2);
int                   Compare_Tree            (const struct Node* tree1, const struct Node* tree2);

struct Node* New_Named_Op (int op, const char* name, struct Node* left, struct Node* right);

#endif
