%{
#include "ast.h"
#include <stdio.h>
#include <stdlib.h>

extern int yylex();
extern int yylineno;
void yyerror(const char *s);

ASTNode *root = NULL;
%}

%union {
    int num;
    char *str;
    struct ASTNode *node;
}

%token <str> IDENTIFIER
%token <num> NUMBER
%token INT_TYPE PRINT ASSIGN PLUS MINUS MUL DIV SEMI

%type <node> program stmt_list stmt expr

%left PLUS MINUS
%left MUL DIV

%%

program:
    stmt_list { root = create_program_node($1); }
    ;

stmt_list:
    stmt { $$ = $1; }
    | stmt_list stmt { link_statements($1, $2); $$ = $1; }
    ;

stmt:
    INT_TYPE IDENTIFIER ASSIGN expr SEMI { $$ = create_int_decl_node($2, $4); free($2); }
    | IDENTIFIER ASSIGN expr SEMI { $$ = create_assign_node($1, $3); free($1); }
    | PRINT IDENTIFIER SEMI { $$ = create_print_node($2); free($2); }
    ;

expr:
    expr PLUS expr { $$ = create_binop_node(NODE_ADD, $1, $3); }
    | expr MINUS expr { $$ = create_binop_node(NODE_SUB, $1, $3); }
    | expr MUL expr { $$ = create_binop_node(NODE_MUL, $1, $3); }
    | expr DIV expr { $$ = create_binop_node(NODE_DIV, $1, $3); }
    | IDENTIFIER { $$ = create_var_node($1); free($1); }
    | NUMBER { $$ = create_const_node($1); }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s\n", yylineno, s);
}
