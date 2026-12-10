%{
#include <stdio.h>
#include <math.h>

#include <var.h>
%}

%token  DOUBLE
%token  NAME

%union
{
        int     lv_int;
        double  lv_double;
}

%type <lv_double> DOUBLE expr
%type <lv_int> NAME

%left '+' '-'
%left '*' '/'
%right '^'
%right UNARY

%{

void
gram_error(char *s)
{
	fprintf(stderr, "calc: %s\n", s);
}

%}

%%

example
        : /* empty */
        | example command '\n'
		 { fflush(stderr); fflush(stdout); }
	;

command
        : expr
		{ printf("%g\n", $1); }
	| NAME '=' expr
		{ assign($1, $3); }
        | error
	;

expr
        : DOUBLE
                { $$ = $1; }
	| NAME
		{ $$ = recall($1); }
        | '(' expr ')'
                { $$ = $2; }
        | '-' expr
                %prec UNARY
                { $$ = -$2; }
	| expr '^' expr
		{ $$ = pow($1, $3); }
        | expr '*' expr
                { $$ = $1 * $3; }
        | expr '/' expr
                {
			if ($3 == 0)
			{
				yyerror("division by zero");
				$$ = 0;
			}
			else
				$$ = $1 / $3;
		}
        | expr '+' expr
                { $$ = $1 + $3; }
        | expr '-' expr
                { $$ = $1 - $3; }
	;
