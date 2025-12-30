# Minimal C compiler (step 1)

This repository contains a small, hand-written lexer and parser in C++ that compiles a tiny subset of C: specifically `int main() { return <number>; }` into x86 and x86_64 assembly (Intel syntax / GAS compatible).

Build:

    make

Usage:

    ./c0 test/test.c --arch x86_64 -o out.s

