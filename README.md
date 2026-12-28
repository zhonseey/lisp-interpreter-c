# Title: LISP-like interpreter using Flex/Bison
Name: Ali Zhansaya
Date: 20.12.2025

## Synopsis
This project implements a small Lisp-like interpreter using Flex/Bison.
It supports:
- Natural numbers (Nat), Strings (Str), Booleans (Bool), Pairs (Pair), Nil
- Arithmetic: +, -, *, /
- Comparisons: <, >, ==
- Variables and assignment: (= x expr)
- Sequencing: (begin e1 e2 ... en)
- Conditional expression: (if cond then else) with strict Bool condition
- Runtime type checking and clear error messages (TypeError / NameError / ArityError / RuntimeError)
- (type-of expr): returns the runtime type as a string

## Files
- Makefile: build rules
- token.l: lexer (Flex)
- ast.y: parser (Bison)
- main.c: program entry; initializes global environment and installs built-ins
- data.h / data.c: runtime data representation (Nat/Bool/Str/Sym/Nil/Pair/Bop) + printing
- env.h / env.c: environment for variable bindings
- eval.h / eval.c: evaluator (interpreter) for expressions
- bop.h / bop.c: built-in operations (+, -, *, /, <, >, ==, car, cdr, cons)
- error.h / error.c: global error message utilities
- tests.txt: test inputs

## How to Build
Requirements:
- gcc
- flex
- bison
- make

Build:
make clean
make

## How to Execute
Run the interpreter: ./main
Then type expressions line by line
./main < tests.txt can be used to run using a test file. 

## Remarks
- This interpreter uses strict boolean semantics: the condition of if must be Bool (#t or #f).
- The language provides runtime type checking with informative error messages.
- Strings are supported via double quotes, e.g., "hello".
