#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include <stdio.h>

void generate_llvm_ir(ASTNode *node, FILE *out);

#endif
