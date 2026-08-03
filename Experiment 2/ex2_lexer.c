#include <stdio.h>
#include <string.h>
#include <ctype.h>

FILE *fp;

char delim[14] = {
    ' ','\t','\n',',',';','(',')','{','}','[',']','#','<','>'
};

char oper[7] = {
    '+','-','*','/','%','=','!'
};

char key[21][12] = {
    "int","float","char","double","bool","void",
    "extern","unsigned","goto","static","class",
    "struct","for","if","else","return",
    "register","long","while","do","switch"
};

char predirect[2][12] = {
    "include","define"
};

char header[6][15] = {
    "stdio.h","conio.h","malloc.h",
    "process.h","string.h","ctype.h"
};

int fop = 0, numflag = 0, f = 0;
char c, ch, sop;

void skipcomment(void);
void analyze(void);
void check(char t[]);
int isdelim(char c);
int isop(char c);

int main()
{
    char fname[100];

    printf("Enter filename: ");
    scanf("%99s", fname);

    fp = fopen(fname, "r");

    if (fp == NULL)
    {
        printf("The file doesn't exist.\n");
        return 1;
    }

    analyze();

    fclose(fp);

    printf("\nEnd of file\n");
    return 0;
}

void analyze()
{
    char token[50];
    int j = 0;

    while ((c = getc(fp)) != EOF)
    {
        if (c == '/')
        {
            skipcomment();
        }
        else if (c == '"')
        {
            while ((c = getc(fp)) != '"' && c != EOF);
        }
        else if (isalpha(c))
        {
            if (f == 0 && j > 0)
            {
                token[j] = '\0';
                check(token);
                numflag = 0;
                j = 0;
            }

            token[j++] = c;
            f = 1;
        }
        else if (isalnum(c))
        {
            token[j++] = c;
        }
        else if (isdigit(c))
        {
            token[j++] = c;
            numflag = 1;
        }
        else
        {
            if (isdelim(c))
            {
                if (f == 1 || numflag == 1)
                {
                    token[j] = '\0';
                    check(token);

                    numflag = 0;
                    f = 0;
                    j = 0;
                }

                if (c != ' ' && c != '\t' && c != '\n')
                    printf("Delimiter\t%c\n", c);
            }
            else if (isop(c))
            {
                if (f == 1 || numflag == 1)
                {
                    token[j] = '\0';
                    check(token);

                    numflag = 0;
                    f = 0;
                    j = 0;
                }

                if (fop == 1)
                {
                    printf("Operator\t%c%c\n", c, sop);
                    fop = 0;
                }
                else
                {
                    printf("Operator\t%c\n", c);
                }
            }
        }
    }

    if (j > 0)
    {
        token[j] = '\0';
        check(token);
    }
}

int isdelim(char c)
{
    int i;

    for (i = 0; i < 14; i++)
    {
        if (c == delim[i])
            return 1;
    }

    return 0;
}

int isop(char c)
{
    int i, j;
    char ch2;

    for (i = 0; i < 7; i++)
    {
        if (c == oper[i])
        {
            ch2 = getc(fp);

            for (j = 0; j < 7; j++)
            {
                if (ch2 == oper[j])
                {
                    fop = 1;
                    sop = ch2;
                    return 1;
                }
            }

            ungetc(ch2, fp);
            return 1;
        }
    }

    return 0;
}

void check(char t[])
{
    int i;

    if (strlen(t) == 0)
        return;

    if (numflag == 1)
    {
        printf("Number\t\t%s\n", t);
        return;
    }

    for (i = 0; i < 2; i++)
    {
        if (strcmp(t, predirect[i]) == 0)
        {
            printf("Preprocessor Directive\t%s\n", t);
            return;
        }
    }

    for (i = 0; i < 6; i++)
    {
        if (strcmp(t, header[i]) == 0)
        {
            printf("Header File\t%s\n", t);
            return;
        }
    }

    for (i = 0; i < 21; i++)
    {
        if (strcmp(t, key[i]) == 0)
        {
            printf("Keyword\t\t%s\n", t);
            return;
        }
    }

    printf("Identifier\t%s\n", t);
}

void skipcomment()
{
    ch = getc(fp);

    if (ch == '/')
    {
        while ((ch = getc(fp)) != '\n' && ch != EOF);
    }
    else if (ch == '*')
    {
        int end = 0;

        while (!end && (ch = getc(fp)) != EOF)
        {
            if (ch == '*')
            {
                c = getc(fp);

                if (c == '/')
                    end = 1;
                else
                    ungetc(c, fp);
            }
        }
    }
    else
    {
        ungetc(ch, fp);
    }
}