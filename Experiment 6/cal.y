%{
#include <stdio.h>
#include <stdlib.h>

#define YYSTYPE double

int yylex();
void yyerror(const char *s);
%}

%token NUM

%left '+' '-'
%left '*' '/'
%right UMINUS

%%

Statement:
        E               { printf("Answer: %g\n", $1); }
      | Statement '\n'
      ;

E:
        E '+' E         { $$ = $1 + $3; }
      | E '-' E         { $$ = $1 - $3; }
      | E '*' E         { $$ = $1 * $3; }
      | E '/' E         { $$ = $1 / $3; }
      | '-' E %prec UMINUS { $$ = -$2; }
      | '(' E ')'       { $$ = $2; }
      | NUM             { $$ = $1; }
      ;

%%

int main()
{
    printf("Enter the expression:\n");
    yyparse();
    return 0;
}

void yyerror(const char *s)
{
    printf("Invalid Expression\n");
}
