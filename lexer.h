#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <assert.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

enum TokType
{
    T_NUM = 1,   // число
    T_ID,        // имя переменной 

    T_PLUS,      // +
    T_MINUS,     // -
    T_MUL,       // *
    T_DIV,       // /

    T_LPAR,      // (
    T_RPAR,      // )
    T_LBRACE,    // {
    T_RBRACE,    // }
    T_SEMI,      // ;
    T_ASSIGN,    // =

    T_EQ,        // ==
    T_NEQ,       // !=
    T_LT,        // <
    T_GT,        // >
    T_LE,        // <=
    T_GE,        // >=

    T_IF,        // pirate
    T_ELSE,      // marine
    T_WHILE,     // sail
    T_PRINT,     // shout

    T_END,        // $ - конец программы]

    T_FUNC,
    T_RETURN,
    T_COMMA,
};

struct Token
{
    char name[64];
    int type;
    double value;   
    int pos;    
};

struct Token* Lexer_Run               (const char* src, int* count);
void          skip_space_and_comments (const char* src, int* p);
struct Token  Read_NUM                (const char* src, int* p);
struct Token  Make_Token              (int type, int pos);
void          Add                     (struct Token** tokens, int* count, int* capacity, struct Token tok);
void          Lexer_Error             (int pos, const char* msg);
struct Token  Read_ID                 (const char* src, int* p);
#endif