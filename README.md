# Zara Programming Language Compiler

## Project Overview

The **Zara Programming Language Compiler** is a group project undertaken as part of the Compiler Construction (CCS 3207) course in the Bachelor of Science in Computer Science programme.

The project focuses on the design and implementation of a compiler for Zara, a newly designed programming language. It involves exploring and implementing the different phases of compiler construction, from symbol table management and lexical analysis to syntax analysis, semantic analysis, code optimization, and machine code generation.

The project will be developed collaboratively over 11 weeks using GitHub for version control and project management.

## Project Objectives

- Design and implement a compiler for the Zara programming language.
- Implement the major phases of compiler construction.
- Support Zara's specified data types, operators, control structures, subprograms, and object-oriented features.
- Detect and report lexical, syntax, and semantic errors.
- Generate and optimize intermediate code.
- Generate low-level assembly or machine instructions.
- Demonstrate the functionality of the completed compiler using sample Zara programs.

## Zara Language Features

The Zara programming language is designed to support the following features:

### 1. Data Types
- Integer
- Float
- String
- Array
- Stack

### 2. Operators
- Assignment (`=`)
- Multiplication (`*`)
- Division (`/`)
- Subtraction (`-`)
- Greater Than (`>`)
- Equality (`==`)

### 3. Control Structures
- If-else statements
- Do-while loops
- For loops

### 4. Subprograms
- Functions
- Methods

### 5. Object-Oriented Features
- Classes
- Objects
- Inheritance

## Group Members

This project is undertaken by a group of exactly five students.

| No. | Group Member | Registration Number | Responsibility |
|---|---|---|---|
| 1 | Esther Kamau | C026-01-0762/2024 |  |
| 2 | Maxwell Chege | C026-01-0734/2024 |  |
| 3 | Ruth Ndua | C026-01-2811/2024 |  |
| 4 | Lorna Kyalo | C026-01-0773/2024 |  |
| 5 | Tabitha Macharia | C026-01-0777/2024 | |

**Group Leader:** Esther Kamau

## Project Roadmap

The project is implemented in the following stages (all complete):

| Week | Task | Status |
|---|---|---|
| Week 1 | Overview of Compilers and Symbol Table | Complete |
| Week 2 | Lexical Analysis | Complete |
| Week 3 | Syntax Analysis – Top-Down Parsing | Complete |
| Week 4 | Syntax Analysis – Bottom-Up Parsing | Complete |
| Week 5 | Semantic Analysis | Complete |
| Week 6 | Syntax-Directed Translation | Complete |
| Week 7 | Intermediate Representation (Three-Address Code) | Complete |
| Week 8 | Code Optimization | Complete |
| Week 9 | Object-Oriented Code | Complete |
| Week 10 | Machine Code Generation | Complete |
| Week 11 | Error Handling and Recovery | Complete |

## Build and Run

Requirements: a C++11 compiler (developed with MinGW `g++` on Windows).

```bash
g++ -std=c++11 -Iinclude src/main.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp src/interpreter.cpp -o zara_compiler.exe

./zara_compiler.exe examples/week03_topdown.zara                 # Weeks 1-5 pipeline
./zara_compiler.exe examples/week06_sdt.zara --sdt               # Week 6
./zara_compiler.exe examples/week07_tac.zara --tac               # Week 7
./zara_compiler.exe examples/week08_optimization.zara --opt      # Week 8
./zara_compiler.exe examples/week09_oop.zara --oop               # Week 9
./zara_compiler.exe examples/week10_machine_code.zara --asm      # Week 10
./zara_compiler.exe examples/week11_errors.zara --diag           # Week 11 (exit code 1)
./zara_compiler.exe examples/student_example.zara --run          # Extension: execute the program
```

Per-week demonstrations are in `demonstrations/` (index: `demonstrations/README.md`),
per-week documentation in `docs/week01..week11_*_demonstration.md`, unit tests
`tests/test_week01..test_week11_*.cpp` (all passing), and the technical report is
`docs/DESIGN_AND_DOCUMENTATION.md`. Sample programs are in `examples/`.



**Course:** CCS 3207 – Compiler Construction  
**Programme:** Bachelor of Science in Computer Science  
**Academic Year:** 2026  
**Project:** Zara Programming Language Compiler
