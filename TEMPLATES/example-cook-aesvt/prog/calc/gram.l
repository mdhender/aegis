%{
#include <math.h>
#include <gram.yacc.h>
%}
%%
[ \t]+      ;
[0-9]+(\.[0-9]*)?([eE][+-]?[0-9]+)?    {
                yylval.lv_double = atof(yytext);
                return DOUBLE;
        }
[a-z]   {
                yylval.lv_int = yytext[0] - 'a';
                return NAME;
        }
\n      |
.       return yytext[0];

%%

int yywrap(void) { return 1; }
