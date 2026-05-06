# End-to-End LLVM-based DSL Compiler

An end-to-end compiler for a custom Domain-Specific Language (DSL), developed from scratch using Flex, Bison, and C, targeting LLVM IR generation.

## Project Description
This project implements a complete compilation pipeline, from lexical analysis to native machine code execution. It features a custom DSL that supports integer declarations, assignments, arithmetic expressions, and print statements. 
The compiler generates LLVM Intermediate Representation (IR), which is then compiled to native assembly and an executable binary via the LLVM `llc` backend and `clang`.

## Features
- **Lexical Analysis:** Flex tokenizes the source code.
- **Syntax Analysis:** Bison parses tokens and builds an Abstract Syntax Tree (AST).
- **Semantic Analysis:** Validates variable declarations and types using a custom Symbol Table.
- **Code Generation:** Direct text-based LLVM IR emission (`.ll` files).
- **Backend Compilation:** Leverages `llc` and `clang` for assembling into a native binary.

## Tools Used
- **C Language** (Compiler logic, AST, Semantic, Codegen)
- **Flex** (Lexer)
- **Bison** (Parser)
- **LLVM** (`llc` backend)
- **Clang/GCC** (C compiler and assembler)
- **GNU Make** (Build system)

## Steps to Run

1. **Prerequisites**: Ensure you have `flex`, `bison`, `clang`, and `llvm` installed.
2. **Compile the Compiler**:
   ```bash
   make
   ```
3. **Compile and Run a DSL Script**:
   ```bash
   make test
   ```
   *This command runs `./compiler test/sample.dsl`, compiles the resulting `output/out.ll` to `output/out.s` using `llc`, compiles the assembly to `output/out` using `clang`, and finally executes it.*

## Sample Input/Output

### Input (`test/sample.dsl`)
```
int a = 10;
int b = 20;
int c = a + b * 2;
int d = c - 5;
print c;
print d;
```

### Output
```
50
45
```

## Team Details
- **Name:** [Your Name]
- **Registration Number:** [Your RegNo]
