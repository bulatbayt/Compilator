#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

static const struct Token* s = NULL;   // массив токенов (раньше это была строка)
static int p = 0;                      // номер текущего токена

int  GetG (const struct Token* tokens);
int  GetE ();
int  GetT ();
int  GetP ();
int  GetN ();
void SyntaxError ();

int main (int argc, char* argv[])
{
    const char* program = "// первая\n// вторая\n5$";

    int count = 0;
    struct Token* tokens = Lexer_Run (program, &count);

    printf ("%d\n", GetG (tokens));

    free (tokens);
    return 0;
}

int GetG (const struct Token* tokens)
{
    s = tokens;
    p = 0;

    int val = GetE ();

    if (s[p].type != T_END)
        SyntaxError ();

    p++;
    return val;
}

int GetE ()
{
    int val = GetT ();

    while (s[p].type == T_PLUS || s[p].type == T_MINUS)
    {
        int op = s[p].type;
        p++;
        int val2 = GetT ();

        if (op == T_PLUS)
            val += val2;
        else
            val -= val2;
    }

    return val;
}

int GetT ()
{
    int val = GetP ();

    while (s[p].type == T_MUL || s[p].type == T_DIV)
    {
        int op = s[p].type;
        p++;
        int val2 = GetP ();

        if (op == T_MUL)
        {
            val *= val2;
        }
        else
        {
            if (val2 == 0)
            {
                printf ("Division by zero\n");
                exit (1);
            }
            val /= val2;
        }
    }

    return val;
}

int GetP ()
{
    if (s[p].type == T_LPAR)
    {
        p++;
        int val = GetE ();

        if (s[p].type != T_RPAR)
            SyntaxError ();

        p++;
        return val;
    }

    if (s[p].type == T_MINUS)
    {
        p++;
        return -GetP ();
    }
    else 
        return GetN ();
}

int GetN ()
{
    if (s[p].type != T_NUM)
        SyntaxError ();

    int val = s[p].value;
    p++;

    return val;
}

void SyntaxError ()
{
    printf ("Syntax Error at pos %d\n", s[p].pos);
    exit (1);
}
