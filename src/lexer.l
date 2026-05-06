%{
#include "ast.h"
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void yyerror(const char *s);
%}

%option noyywrap
%option yylineno

%%

"int"       { return INT_TYPE; }
"print"     { return PRINT; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval.str = strdup(yytext); return IDENTIFIER; }
[0-9]+      { yylval.num = atoi(yytext); return NUMBER; }

"="         { return ASSIGN; }
"+"         { return PLUS; }
"-"         { return MINUS; }
"*"         { return MUL; }
"/"         { return DIV; }
";"         { return SEMI; }

[ \t]+      { /* Ignore whitespace */ }
\n          { yylineno++; }
.           { printf("Unknown character: %s\n", yytext); }

%%
