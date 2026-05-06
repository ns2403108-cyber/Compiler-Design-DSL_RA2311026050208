#ifndef AST_H
#define AST_H

typedef enum {
    NODE_INT_DECL,
    NODE_ASSIGN,
    NODE_ADD,
    NODE_SUB,
    NODE_MUL,
    NODE_DIV,
    NODE_PRINT,
    NODE_VAR,
    NODE_CONST,
    NODE_PROGRAM
} NodeType;

typedef struct ASTNode {
    NodeType type;
    struct ASTNode *left;
    struct ASTNode *right;
    char *name;   // For variables
    int value;    // For constants
    struct ASTNode *next; // For linking statements in a program
} ASTNode;

ASTNode* create_program_node(ASTNode *stmt_list);
ASTNode* create_int_decl_node(char *name, ASTNode *expr);
ASTNode* create_assign_node(char *name, ASTNode *expr);
ASTNode* create_binop_node(NodeType type, ASTNode *left, ASTNode *right);
ASTNode* create_print_node(char *name);
ASTNode* create_var_node(char *name);
ASTNode* create_const_node(int value);

void link_statements(ASTNode *stmt_list, ASTNode *stmt);
void free_ast(ASTNode *node);

#endif
