

#include "lexer.h"

#define LEN_MAX 64

struct Token* Lexer_Run (const char* src, int* count)
{
    int capacity = 64;
    *count = 0;

    struct Token* tokens = (struct Token*) calloc ((size_t) capacity, sizeof (struct Token));
    assert (tokens != NULL);

    int p   = 0;
    int end = 0;

    while (!end)
    {
        skip_space_and_comments (src, &p);
        char c = src[p];

        if (c == '\0')
            Lexer_Error (p, "expected '$' at the end of the program");

        if (isdigit ((unsigned char) c))
        {
            Add (&tokens, count, &capacity, Read_NUM (src, &p));
            continue;
        }

        if (isalpha ((unsigned char) c) || c == '_')
        {
            Add (&tokens, count, &capacity, Read_ID (src, &p));
            continue;
        }

        int type = 0;

        switch (c)
        {
            case '+': type = T_PLUS;   break;
            case '-': type = T_MINUS;  break;
            case '*': type = T_MUL;    break;
            case '/': type = T_DIV;    break;
            case '(': type = T_LPAR;   break;
            case ')': type = T_RPAR;   break;
            case '$': type = T_END;    end = 1; break;
            case ';': type = T_SEMI;   break;
            case ',': type = T_COMMA;   break;
            case '{': type = T_LBRACE; break;
            case '}': type = T_RBRACE; break;
            case '=': 
            {
                c = src[p+1];
                if (c == '=')
                {
                    type = T_EQ;
                    p++;
                }
                else
                    type = T_ASSIGN; 
                break;
            }

            case '!': 
            {
                c = src[p+1];
                if (c == '=')
                {
                    type = T_NEQ;
                    p++;
                }
                else 
                    Lexer_Error (p, "uncorrect opperation: Expected !="); 
                break;
            }

            case '<': 
            {
                c = src[p+1];
                if (c == '=')
                {
                    type = T_LE;
                    p++;
                }
                else
                    type = T_LT; 
                break;
            }

            case '>': 
            {
                c = src[p+1];
                if (c == '=')
                {
                    type = T_GE;
                    p++;
                }
                else
                    type = T_GT; 
                break;
            }


            default:
            {
                char msg[64] = { 0 };
                snprintf (msg, sizeof (msg), "unexpected character '%c'", c);
                Lexer_Error (p, msg);
            }
        }

        Add (&tokens, count, &capacity, Make_Token (type, p));
        p++;
    }

    return tokens;
}

void skip_space_and_comments (const char* src, int* p)
{
    while (isspace ((unsigned char) src[*p]) || (src[*p] == '/' && src[*p + 1] == '/'))
    {
        if (src[*p] == '/')
        {
            while (src[*p] != '\n' && src[*p] != '\0')
                (*p)++;
        }
        else
        {
            (*p)++;
        }
    }
}

struct Token Read_NUM (const char* src, int* p)
{
    errno = 0;
    int start = *p; 

    char* end = NULL;
    double val = strtod(src + *p, &end);
    if (end == src + *p) Lexer_Error(start, "expected number");

    *p = end - src;
    if (errno == ERANGE) Lexer_Error(start, "number is out of range");

    struct Token tok = { 0 };
    tok.type  = T_NUM;
    tok.value = val;
    tok.pos   = start;

    return tok;
}

 struct Token Make_Token (int type, int pos)
{
    struct Token tok = { 0 };
    tok.type = type;
    tok.pos  = pos;

    return tok;
}

 void Add (struct Token** tokens, int* count, int* capacity, struct Token tok)
{
    if (*count == *capacity)
    {
        *capacity *= 2;

        *tokens = (struct Token*) realloc (*tokens, (size_t) *capacity * sizeof (struct Token));
        assert (*tokens != NULL);
    }

    (*tokens)[*count] = tok;
    (*count)++;
}

 void Lexer_Error (int pos, const char* msg)
{
    printf ("Lexer Error at pos %d: %s\n", pos, msg);
    exit (1);
}

struct Token Read_ID (const char* src, int* p)
{
    struct Token tok = { 0 };
    tok.type = T_ID;
    tok.pos  = *p;

    int len = 0;
    while (isalnum ((unsigned char) src[*p]) || src[*p] == '_')
    {
        if (len >= LEN_MAX - 1)
            Lexer_Error (tok.pos, "name is too long");

        tok.name[len] = src[*p];
        len++;
        (*p)++;
    } // switch case
    tok.name[len] = '\0';

    if (strcmp(tok.name, "pirate") == 0) tok.type = T_IF;
    else if (strcmp(tok.name, "marine") == 0) tok.type = T_ELSE;
    else if (strcmp(tok.name, "sail")   == 0) tok.type = T_WHILE;
    else if (strcmp(tok.name, "shout") == 0)  tok.type = T_PRINT;
    else if (strcmp(tok.name, "crew") == 0)  tok.type = T_FUNC;
    else if (strcmp(tok.name, "treasure") == 0)  tok.type = T_RETURN;


    return tok;
}