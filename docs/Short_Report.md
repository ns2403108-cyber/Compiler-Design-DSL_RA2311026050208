# End-to-End LLVM-Based DSL Compiler: Project Report

## 1. Introduction
This project implements a fully functional, end-to-end compiler for a custom Domain-Specific Language (DSL). The compiler translates high-level DSL source code—featuring variable declarations, arithmetic expressions, and print statements—into native machine code. It achieves this by bridging traditional compiler frontend tools (Flex and Bison) with a modern backend (LLVM), effectively demonstrating the complete compilation pipeline.

## 2. System Architecture
The compiler is designed using a robust, modular, multi-pass architecture, ensuring separation of concerns across different phases of compilation:

- **Frontend (Lexical & Syntax Analysis):** 
  The source code is first processed by the Lexer (Flex), which converts the raw text into a stream of tokens. These tokens are consumed by the Parser (Bison), which enforces the grammatical rules of the DSL using a Context-Free Grammar (CFG). Upon successful parsing, an Abstract Syntax Tree (AST) is dynamically constructed in memory to represent the hierarchical structure of the program.

- **Middle-end (Semantic Analysis):** 
  Before any code generation occurs, the AST undergoes a semantic pass. This phase traverses the tree to populate a Symbol Table, ensuring that all variables are declared before they are used, preventing duplicate declarations, and verifying that operations are semantically valid.

- **Backend (Intermediate Representation & Native Code Generation):** 
  The verified AST is traversed one final time to generate LLVM Intermediate Representation (IR). Instead of relying on complex external C++ APIs, the compiler emits highly optimized, textual LLVM IR (`.ll`). The LLVM toolchain and Clang are then utilized to lower this IR into native assembly (`.s`) and link it into a final executable binary.

## 3. Modules Explanation

### 3.1 Lexical Analyzer (`lexer.l`)
Built using Flex, this module defines the regular expressions required to recognize the language's terminal symbols. It identifies keywords (e.g., `int`, `print`), alphanumeric identifiers, numeric constants, and mathematical operators (`+`, `-`, `*`, `/`, `=`), while safely ignoring whitespaces and tracking line numbers for error reporting.

### 3.2 Syntax Analyzer (`parser.y`)
Developed with Bison, the parser defines the language's grammar rules. It resolves operator precedence and associativity (e.g., ensuring multiplication happens before addition). As it reduces rules, it triggers C functions to allocate and link nodes, effectively building the AST from the bottom up.

### 3.3 Abstract Syntax Tree (`ast.h`, `ast.c`)
The AST module provides the core data structures (`ASTNode`) that represent language constructs such as binary operations, variable assignments, and print functions. It includes memory management routines to dynamically allocate nodes during parsing and safely deallocate them once compilation is complete.

### 3.4 Semantic Analyzer (`semantic.h`, `semantic.c`)
This module implements the Symbol Table using a linked list structure. It performs a recursive descent over the AST to perform static checks. If a semantic violation is detected (such as an undeclared variable being assigned a value), the compilation gracefully halts, providing an informative error message to the user.

### 3.5 LLVM IR Code Generator (`codegen.h`, `codegen.c`)
The Code Generator maps AST nodes directly to LLVM IR instructions. It manages the allocation of LLVM virtual registers (maintaining strict sequential numbering) and translates high-level operations into LLVM's Static Single Assignment (SSA) form. For instance, `print` statements are dynamically mapped to external `printf` calls linked from the standard C library.

## 4. Execution Flow & Output Verification

### 4.1 Sample Input (`test/sample.dsl`)
The following script tests all supported features of the DSL, including operator precedence and multi-variable arithmetic:
```text
int a = 10;
int b = 20;
int c = a + b * 2;
int d = c - 5;
print c;
print d;
```

### 4.2 Compilation & Execution
When the command `make test` is invoked, the compiler successfully parses the input, performs semantic validation, and generates `output/out.ll`. Clang then compiles this IR into an executable.

**Console Output:**
```text
Parsing successful!
Semantic analysis successful!
LLVM IR generated at output/out.ll
50
45
```
The output confirms that `10 + (20 * 2) = 50` and `50 - 5 = 45`.

## 5. Conclusion
This project successfully demonstrates the creation of a modern compiler. By targeting LLVM IR, the custom DSL inherits the powerful backend optimizations and cross-platform native execution capabilities of the LLVM infrastructure, resulting in a scalable and professional compiler design.
