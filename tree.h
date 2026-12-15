#ifndef TREE_H
#define TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <sys/stat.h>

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
};

enum NodeType
{
    NUM = 1,
    VAR = 2,
    OP  = 3
};

struct Node           *New_Node               (int type, double val, struct Node *left, struct Node *right);
void                  Tree_Destroy            (struct Node* node);
void                  Graph_Dump              (const struct Node* root, const char* dot_file, const char* png_file);
void                  Run_Draw                (const struct Node* node, FILE* out);
struct Node*          New_var                 ( const char* name);
void                  Save_Tree               (struct Node* node, FILE* file_save);
struct Node*          Load_Tree_From_Buffer   (char** ptr);
int                   ReadFromFile            (const char* name_file, char** buffer);
void                  Upload_Data             (char** buffer, struct Node** Tree_1, const char* database);
void                  SkipSpace               (char **ptr);

#endif
