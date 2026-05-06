#include "semantic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Symbol *sym_table = NULL;

void add_symbol(char *name) {
    Symbol *sym = (Symbol*)malloc(sizeof(Symbol));
    sym->name = strdup(name);
    sym->next = sym_table;
    sym_table = sym;
}

int check_symbol(char *name) {
    Symbol *current = sym_table;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

int semantic_analysis(ASTNode *node) {
    if (!node) return 1;

    int valid = 1;
    if (node->type == NODE_PROGRAM) {
        valid &= semantic_analysis(node->left);
    } else {
        ASTNode *stmt = node;
        while (stmt != NULL) {
            if (stmt->type == NODE_INT_DECL) {
                if (check_symbol(stmt->name)) {
                    fprintf(stderr, "Semantic Error: Variable '%s' already declared.\n", stmt->name);
                    valid = 0;
                } else {
                    add_symbol(stmt->name);
                    valid &= semantic_analysis(stmt->left);
                }
            } else if (stmt->type == NODE_ASSIGN) {
                if (!check_symbol(stmt->name)) {
                    fprintf(stderr, "Semantic Error: Variable '%s' not declared before assignment.\n", stmt->name);
                    valid = 0;
                }
                valid &= semantic_analysis(stmt->left);
            } else if (stmt->type == NODE_PRINT) {
                if (!check_symbol(stmt->name)) {
                    fprintf(stderr, "Semantic Error: Variable '%s' not declared before print.\n", stmt->name);
                    valid = 0;
                }
            } else if (stmt->type == NODE_VAR) {
                if (!check_symbol(stmt->name)) {
                    fprintf(stderr, "Semantic Error: Variable '%s' used without declaration.\n", stmt->name);
                    valid = 0;
                }
            }
            
            // Check expressions for binops
            if (stmt->type == NODE_ADD || stmt->type == NODE_SUB || stmt->type == NODE_MUL || stmt->type == NODE_DIV) {
                valid &= semantic_analysis(stmt->left);
                valid &= semantic_analysis(stmt->right);
            }

            stmt = stmt->next;
        }
    }
    return valid;
}

void free_symbols() {
    Symbol *current = sym_table;
    while (current != NULL) {
        Symbol *temp = current;
        current = current->next;
        free(temp->name);
        free(temp);
    }
    sym_table = NULL;
}
