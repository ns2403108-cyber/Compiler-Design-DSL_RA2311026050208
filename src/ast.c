#include "ast.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

ASTNode* create_node(NodeType type) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = type;
    node->left = NULL;
    node->right = NULL;
    node->name = NULL;
    node->value = 0;
    node->next = NULL;
    return node;
}

ASTNode* create_program_node(ASTNode *stmt_list) {
    ASTNode *node = create_node(NODE_PROGRAM);
    node->left = stmt_list;
    return node;
}

ASTNode* create_int_decl_node(char *name, ASTNode *expr) {
    ASTNode *node = create_node(NODE_INT_DECL);
    node->name = strdup(name);
    node->left = expr;
    return node;
}

ASTNode* create_assign_node(char *name, ASTNode *expr) {
    ASTNode *node = create_node(NODE_ASSIGN);
    node->name = strdup(name);
    node->left = expr;
    return node;
}

ASTNode* create_binop_node(NodeType type, ASTNode *left, ASTNode *right) {
    ASTNode *node = create_node(type);
    node->left = left;
    node->right = right;
    return node;
}

ASTNode* create_print_node(char *name) {
    ASTNode *node = create_node(NODE_PRINT);
    node->name = strdup(name);
    return node;
}

ASTNode* create_var_node(char *name) {
    ASTNode *node = create_node(NODE_VAR);
    node->name = strdup(name);
    return node;
}

ASTNode* create_const_node(int value) {
    ASTNode *node = create_node(NODE_CONST);
    node->value = value;
    return node;
}

void link_statements(ASTNode *stmt_list, ASTNode *stmt) {
    if (!stmt_list) return;
    ASTNode *current = stmt_list;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = stmt;
}

void free_ast(ASTNode *node) {
    if (!node) return;
    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->next);
    if (node->name) free(node->name);
    free(node);
}
