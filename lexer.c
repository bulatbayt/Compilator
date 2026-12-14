#include "lexer.h"

int main (int argc, char* argv[])
{
    const char* program = "10 + 202*(3 - 1)$";

    int count = 0;
    struct Token* tokens = Lexer_Run (program, &count);

    Print_Tokens (tokens, count);

    free (tokens);
    return 0;
}

struct Token* Lexer_Run (const char* src, int* count)
{
    int capacity = 64;
    *count = 0;

    struct Token* tokens = (struct Token*) calloc ((size_t) capacity, sizeof (struct Token));
    assert (tokens != NULL);

    int p   = 0;
    int end = 0;

    while (end == 0)
    {
        skip_space (src, &p);
        char c = src[p];

        if (c == '\0')
            Lexer_Error (src, p, "expected '$' at the end of the program");

        if (isdigit ((unsigned char) c))
        {
            Add (&tokens, count, &capacity, Read_NUM (src, &p));  
            continue;
        }

        int type = 0;

        switch (c)
        {
            case '+': type = T_PLUS;  break;
            case '-': type = T_MINUS; break;
            case '*': type = T_MUL;   break;
            case '/': type = T_DIV;   break;
            case '(': type = T_LPAR;  break;
            case ')': type = T_RPAR;  break;
            case '$': type = T_END;   end = 1; break;

            default:
            {
                char msg[64] = { 0 };
                snprintf (msg, sizeof (msg), "unexpected character '%c'", c);
                Lexer_Error (src, p, msg);
            }
        }

        Add (&tokens, count, &capacity, Make_Token (type, p));
        p++;
    }

    return tokens;
}

void skip_space (const char* src, int* p)
{
    while (isspace ((unsigned char) src[*p]))
        (*p)++;
}

struct Token Read_NUM (const char* src, int* p)
{
    int val   = 0;
    int start = *p;

    while ('0' <= src[*p] && src[*p] <= '9')
    {
        int digit = src[*p] - '0';

        if (val > (INT_MAX - digit) / 10)
            Lexer_Error (src, start, "number is too large");

        val = val * 10 + digit;
        (*p)++;
    }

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

void Lexer_Error (const char* src, int pos, const char* msg)
{
    (void) src;

    printf ("Lexer Error at pos %d: %s\n", pos, msg);
    exit (1);
}

void Print_Tokens (const struct Token* tokens, int count)
{
    for (int i = 0; i < count; i++)
    {
        switch (tokens[i].type)
        {
            case T_NUM:   printf ("NUM(%d)", tokens[i].value); break;
            case T_PLUS:  printf ("PLUS");  break;
            case T_MINUS: printf ("MINUS"); break;
            case T_MUL:   printf ("MUL");   break;
            case T_DIV:   printf ("DIV");   break;
            case T_LPAR:  printf ("LPAR");  break;
            case T_RPAR:  printf ("RPAR");  break;
            case T_END:   printf ("END");   break;
            default:      printf ("?");     break;
        }

        if (i + 1 < count)
            printf (" ");
        else
            printf ("\n");
    }
}