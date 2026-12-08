#include <stdio.h>
#include <assert.h>

static const char* s = NULL; static int p = 0;


int GetG ( char* str);
int GetE ();
int GetT ();
int GetP ();
int GetN ();
int SyntaxError();

int main()
{

    printf ("%d", GetG ("10+202+21*20*(219+1)+1$"));

}

int GetG (char* str)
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
            val /= val2;
    }

    //printf ("%d\n", val);
    return val;
}

int GetP ()
{
    if ( s[p] == '(')
    {
        p++;
        int val = GetE ();
        assert (s[p] == ')');
        p++;
        //printf ("%d\n", val);
        return val;
    }

    else
    //printf ("%d\n", val);
        return GetN();
}

int GetN ()
{
    int val = 0;
    while ('0' <= s[p] && s[p] <= '9')
    {
        val = val*10 + s[p] - '0';
        p++;
        //был сдвиг
    }
    //printf ("%d\n", val);
    return val;
}


int SyntaxError()
{
    printf ("Error\n");
    return 0;
}
