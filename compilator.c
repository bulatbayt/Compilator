#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

static const char* s = NULL; static int p = 0;


int GetG (const char* str);
int GetE ( );
int GetT ( );
int GetP ( );
int GetN ( );
int SyntaxError();

int main()
{

    printf ("%d\n", GetG ("10+202+21*20*(219+1)+1$"));

    return 0;
}


int GetG (const char* str )
{
    
    s = str;
    p = 0;

    int val = GetE();

    if (s[p] != '$')
        SyntaxError();

    p++;

    //printf ("%d\n", val);
    return val;
}

int GetE ()
{
    int val = GetT();
    while (s[p] == '+' || s[p] == '-')
    {
        int op = s[p];
        p++;
        int val2 = GetT();
        if (op == '+')
        {
            val += val2;
        }
        else
            val -= val2;
    }

    //printf ("%d\n", val);
    return val;
}

int GetT ()
{
    int val = GetP();
    while (s[p] == '*' || s[p] == '/')
    {
        int op = s[p];
        p++;
        int val2 = GetP();
        if (op == '*')
        {
            val *= val2;
        }
        else
        {
            if (val2 == 0)
            {
                printf ("Thank for delenie na null\n");
                exit (1);
            }
            val /= val2;
            
        }
    }
    return val;
}

int GetP ()
{
    if ( s[p] == '(')
    {
        p++;
        int val = GetE ();
        if (s[p] != ')')
        {
            SyntaxError ();
        }
        p++;
        //printf ("%d\n", val);
        return val;
    }

    else
    {
    //printf ("%d\n", val);
        return GetN();
    }
}

int GetN ( )
{
    int val = 0;
    int start = p;
    while ('0' <= s[p] && s[p] <= '9')
    {
        val = val*10 + s[p] - '0';
        p++;
    }
    if (start == p)
    {
        SyntaxError();
    }
    //printf ("%d\n", val);
    return val;
}


int SyntaxError  ()
{
    if ( s[p] == '\0')
    {
        printf ("Unexpented end of input\n");
        exit (1);
    }
    printf ("Error <%d> %c\n", p, s[p]);
    exit   (1);
    return 0;
}
