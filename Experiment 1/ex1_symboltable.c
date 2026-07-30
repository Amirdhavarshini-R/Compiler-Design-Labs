#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct table
{
    char var[10];
    int value;
};

struct table tbl[20];
int n = 0;

void display();
int search(char variable[]);
void create();
void insert();
void modify();

int main()
{
    int ch, result;
    char v[10];

    do
    {
        printf("\n1.Create  2.Insert  3.Modify  4.Search  5.Display  6.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                create();
                break;

            case 2:
                insert();
                break;

            case 3:
                modify();
                break;

            case 4:
                printf("Enter variable to search: ");
                scanf("%s", v);

                result = search(v);

                if(result == -1)
                    printf("Variable not found\n");
                else
                    printf("Location: %d   Value: %d\n",
                           result + 1, tbl[result].value);
                break;

            case 5:
                display();
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice\n");
        }

    } while(1);

    return 0;
}

void create()
{
    int i, j;

    printf("Enter the number of entries: ");
    scanf("%d", &n);

    printf("Enter variable name and value:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%s%d", tbl[i].var, &tbl[i].value);

        if(tbl[i].var[0] >= '0' && tbl[i].var[0] <= '9')
        {
            printf("Must start with alphabet. Re-enter:\n");
            i--;
            continue;
        }

        for(j = 0; j < i; j++)
        {
            if(strcmp(tbl[i].var, tbl[j].var) == 0)
            {
                printf("Already exists. Re-enter:\n");
                i--;
                break;
            }
        }
    }

    printf("Table after creation:\n");
    display();
}

void insert()
{
    int j;

    if(n >= 20)
    {
        printf("Table is full\n");
        return;
    }

    printf("Enter variable name and value:\n");
    scanf("%s%d", tbl[n].var, &tbl[n].value);

    if(tbl[n].var[0] >= '0' && tbl[n].var[0] <= '9')
    {
        printf("Must start with alphabet\n");
        return;
    }

    for(j = 0; j < n; j++)
    {
        if(strcmp(tbl[n].var, tbl[j].var) == 0)
        {
            printf("Already exists\n");
            return;
        }
    }

    n++;

    printf("Table after insertion:\n");
    display();
}

void modify()
{
    char variable[10];
    int result;

    printf("Enter variable to modify: ");
    scanf("%s", variable);

    result = search(variable);

    if(result == -1)
    {
        printf("Variable not found\n");
    }
    else
    {
        printf("Current value of %s is %d\n",
               tbl[result].var, tbl[result].value);

        printf("Enter new value: ");
        scanf("%d", &tbl[result].value);

        printf("Table after modification:\n");
        display();
    }
}

int search(char variable[])
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(strcmp(tbl[i].var, variable) == 0)
            return i;
    }

    return -1;
}

void display()
{
    int i;

    printf("VARIABLE\t VALUE\n");

    for(i = 0; i < n; i++)
    {
        printf("%s\t\t %d\n", tbl[i].var, tbl[i].value);
    }
}