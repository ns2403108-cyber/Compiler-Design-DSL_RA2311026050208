#include "codegen.h"
#include <stdlib.h>
#include <string.h>

int temp_var_count = 1;

int generate_expr_ir(ASTNode *expr, FILE *out) {
    if (!expr) return 0;
    
    if (expr->type == NODE_CONST) {
        return expr->value; // Will be used immediately, handled by caller or loaded to temp
    } else if (expr->type == NODE_VAR) {
        int reg = temp_var_count++;
        fprintf(out, "  %%%d = load i32, i32* %%%s, align 4\n", reg, expr->name);
        return reg;
    }
    
    int left_reg = 0, right_reg = 0;
    int left_val = 0, right_val = 0;
    int is_left_const = (expr->left->type == NODE_CONST);
    int is_right_const = (expr->right->type == NODE_CONST);
    
    if (is_left_const) { left_val = expr->left->value; }
    else { left_reg = generate_expr_ir(expr->left, out); }
    
    if (is_right_const) { right_val = expr->right->value; }
    else { right_reg = generate_expr_ir(expr->right, out); }
    
    int result_reg = temp_var_count++;
    
    char op[10];
    if (expr->type == NODE_ADD) strcpy(op, "add nsw");
    else if (expr->type == NODE_SUB) strcpy(op, "sub nsw");
    else if (expr->type == NODE_MUL) strcpy(op, "mul nsw");
    else if (expr->type == NODE_DIV) strcpy(op, "sdiv");
    
    fprintf(out, "  %%%d = %s i32 ", result_reg, op);
    if (is_left_const) fprintf(out, "%d, ", left_val);
    else fprintf(out, "%%%d, ", left_reg);
    
    if (is_right_const) fprintf(out, "%d\n", right_val);
    else fprintf(out, "%%%d\n", right_reg);
    
    return result_reg;
}

void generate_stmt_ir(ASTNode *stmt, FILE *out) {
    if (!stmt) return;
    
    if (stmt->type == NODE_INT_DECL) {
        fprintf(out, "  %%%s = alloca i32, align 4\n", stmt->name);
        if (stmt->left->type == NODE_CONST) {
            fprintf(out, "  store i32 %d, i32* %%%s, align 4\n", stmt->left->value, stmt->name);
        } else {
            int reg = generate_expr_ir(stmt->left, out);
            fprintf(out, "  store i32 %%%d, i32* %%%s, align 4\n", reg, stmt->name);
        }
    } else if (stmt->type == NODE_ASSIGN) {
        if (stmt->left->type == NODE_CONST) {
            fprintf(out, "  store i32 %d, i32* %%%s, align 4\n", stmt->left->value, stmt->name);
        } else {
            int reg = generate_expr_ir(stmt->left, out);
            fprintf(out, "  store i32 %%%d, i32* %%%s, align 4\n", reg, stmt->name);
        }
    } else if (stmt->type == NODE_PRINT) {
        int reg = temp_var_count++;
        fprintf(out, "  %%%d = load i32, i32* %%%s, align 4\n", reg, stmt->name);
        int call_reg = temp_var_count++;
        fprintf(out, "  %%%d = call i32 (i8*, ...) @printf(i8* getelementptr inbounds ([4 x i8], [4 x i8]* @.str, i32 0, i32 0), i32 %%%d)\n", call_reg, reg);
    }
}

void generate_llvm_ir(ASTNode *node, FILE *out) {
    if (!node || node->type != NODE_PROGRAM) return;

    // Header
    fprintf(out, "; ModuleID = 'dsl_module'\n");
    fprintf(out, "source_filename = \"dsl_module\"\n\n");
    fprintf(out, "@.str = private unnamed_addr constant [4 x i8] c\"%%d\\0A\\00\", align 1\n\n");
    fprintf(out, "declare i32 @printf(i8*, ...)\n\n");
    fprintf(out, "define i32 @main() {\n");
    fprintf(out, "entry:\n");

    ASTNode *stmt = node->left;
    while (stmt != NULL) {
        generate_stmt_ir(stmt, out);
        stmt = stmt->next;
    }

    // Footer
    fprintf(out, "  ret i32 0\n");
    fprintf(out, "}\n");
}
