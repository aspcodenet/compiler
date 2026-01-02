# Minimal C compiler 

This repository contains a small, hand-written lexer, parser and code generator in C++ that compiles a small subset of C into x86/x86_64 assembly (Intel syntax / GAS compatible).

## Implemented language features ✅

- **Types**: `int`, `char` (character literals with escape sequences `\n`, `\t`, `\\`, `\'`)
- **Literals**: integer (`123`) and character (`'A'`) literals
- **Variables**:
  - Global variable declarations with optional literal initializers (emitted in `.data`)
  - Local variable declarations inside functions with optional initializers
  - Assignments to local and global variables
- **Functions**:
  - Function definitions (return type: `int`)
  - Function parameters of type `int` or `char`
  - Function calls and `return` statements
  - Calling convention support for **x86_64** (first 4 args in registers) and **x86** (cdecl stack-based), limited to a small number of parameters
- **Expressions**:
  - Arithmetic operators: `+`, `-`, `*`, `/` with correct precedence and associativity
  - Parenthesized expressions
- **Tooling / Codegen**:
  - Emits Intel-syntax assembly
  - Globals placed in the data section with literal initializers
- **Lexer features**:
  - Line comments using `//`

## Limitations / Not implemented ⚠️

- No control flow (`if`, `while`, `for`, `switch`)
- No pointer, array, struct, enum, typedef, or `sizeof` support
- No comparison (`<`, `==`, etc.) or logical operators
- Functions currently must return `int`
- Global initializers must be literals (no complex initializers)

## Build

    make

## Usage

    ./c0 test/<file>.c --arch x86_64 -o out.s

## Tests / Examples

See `test/` for example inputs that exercise implemented features (e.g. `func.c`, `vars.c`, `global.c`, `expr.c`).

