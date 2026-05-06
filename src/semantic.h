#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

typedef struct Symbol {
    char *name;
    struct Symbol *next;
} Symbol;

void add_symbol(char *name);
int check_symbol(char *name);
int semantic_analysis(ASTNode *node);
void free_symbols();

#endif
