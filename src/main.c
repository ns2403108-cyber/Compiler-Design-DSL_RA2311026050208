#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "semantic.h"
#include "codegen.h"

extern int yyparse();
extern FILE *yyin;
extern ASTNode *root;

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror("Error opening file");
        return 1;
    }

    if (yyparse() == 0) {
        printf("Parsing successful!\n");
        if (semantic_analysis(root)) {
            printf("Semantic analysis successful!\n");
            
            FILE *out = fopen("output/out.ll", "w");
            if (!out) {
                perror("Error opening output file");
                return 1;
            }
            generate_llvm_ir(root, out);
            fclose(out);
            printf("LLVM IR generated at output/out.ll\n");
        } else {
            printf("Semantic analysis failed.\n");
        }
        free_ast(root);
        free_symbols();
    } else {
        printf("Parsing failed.\n");
    }

    fclose(yyin);
    return 0;
}
