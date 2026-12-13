# Zara Compiler - Design and Documentation

Programme: BSc Computer Science, Year 3  
Course: CCS 3207 Compiler Construction  
Project: Design and Implementation of the Zara Programming Language Compiler (2026)

## 1. Overview
Zara is a new programming language supporting:
- Data types: Integer, Float, String, Array, Stack
- Operators: `=` (assignment), `*`, `/`, `-`, `>`, `==` (plus `+` required for arithmetic)
- Control structures: if-else, do-while, for loops
- Subprograms: functions and methods
- Object-oriented features: classes, objects, inheritance

The compiler is implemented in C++ (modular: `include/` headers, `src/` implementations) for resource efficiency and maintainability.

## 2. Architecture

```
Source (.zara)
   |
   v
Lexer (Week 2) ----> Tokens
   |
   v
Top-Down Parser (Week 3, recursive descent) ----> AST
   |                                        \
   v                                         v
Bottom-Up Parser (Week 4, shift-reduce)   Semantic Analyzer (Week 5)
   |                                        |
   +--------> Symbol Table (Week 1) <-------+
```

Planned (Weeks 6-11): syntax-directed translation, three-address code, optimization, OOP code generation, machine code generation, error recovery.

## 3. Implemented Weeks

### Week 1 - Symbol Table (`include/symbol_table.h`, `src/symbol_table.cpp`)
Supports Integer, Float, String, Array, Stack; add, update, search, retrieve, scoped nesting (global/function/class), duplicate rejection. Demonstrated by `demonstrations/demonstrate_week01_symbol_table.cpp` with `examples/week01_symbol_table.zara`.

### Week 2 - Lexical Analysis (`include/lexer.h`, `src/lexer.cpp`)
Regex/hand-written scanner recognizing keywords, datatypes, identifiers, integer/float/string literals, operators (`= * / - > == + ->`), delimiters, comments; lexical error reporting with line/column. Demonstrated by `demonstrations/demonstrate_week02_lexical_analyzer.cpp` with `examples/week02_lexical.zara`.

### Week 3 - Top-Down Parsing (`include/parser.h`, `src/parser.cpp`)
Recursive descent parser for expressions, if-else, for, do-while, functions, methods, classes with inheritance; builds AST. Demonstrated by `demonstrations/demonstrate_week03_topdown_parser.cpp` with `examples/week03_topdown.zara`.

### Week 4 - Bottom-Up Parsing (`include/bottomup_parser.h`, `src/bottomup_parser.cpp`)
Shift-reduce operator-precedence parser for arithmetic expressions; produces parse trace; reports conflicts (dangling-else shift resolution). Demonstrated by `demonstrations/demonstrate_week04_bottomup_parser.cpp` with `examples/week04_bottomup.zara`.

### Week 5 - Semantic Analysis (`include/semantic.h`, `src/semantic.cpp`)
Type checking, scope management via symbol table, function/method validation, array/stack type consistency, return-type checking. Demonstrated by `demonstrations/demonstrate_week05_semantic_analyzer.cpp` with `examples/week05_semantic_valid.zara` and `examples/week05_semantic_invalid.zara`.

### Week 6 - Syntax-Directed Translation (`include/sdt.h`, `src/sdt.cpp`)
Walks the AST with synthesized `place` attributes, emitting intermediate instructions (fresh temporaries/labels) for expressions, calls, if/for/while/do-while, functions and classes. Demonstrated by `demonstrations/demonstrate_week06_syntax_directed_translation.cpp` with `examples/week06_sdt.zara`; also `./zara_compiler.exe examples/week06_sdt.zara --sdt`.

### Week 7 - Three-Address Code (`include/tac.h`, `src/tac.cpp`)
Formal TAC quadruples (`TacInstr {op, arg1, arg2, result}`): one operator per instruction, explicit labels/jumps, plus `call/print/ret/new/index/member` forms. Demonstrated by `demonstrations/demonstrate_week07_three_address_code.cpp` with `examples/week07_tac.zara`; also `./zara_compiler.exe examples/week07_tac.zara --tac`.

### Week 8 - Code Optimization (`include/optimizer.h`, `src/optimizer.cpp`)
Constant folding/propagation (invalidated at labels/jumps for loop safety), dead code elimination by backward liveness, and loop-invariant code motion; pipeline fold -> DCE -> LICM -> DCE. Demonstrated by `demonstrations/demonstrate_week08_code_optimization.cpp` with `examples/week08_optimization.zara` (20 -> 18 instructions); also `./zara_compiler.exe examples/week08_optimization.zara --opt`.

## 4. Build and Run

```bash
g++ -std=c++11 -Iinclude src/main.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp -o zara_compiler.exe
./zara_compiler.exe examples/week03_topdown.zara
./zara_compiler.exe examples/week06_sdt.zara --sdt
./zara_compiler.exe examples/week07_tac.zara --tac
./zara_compiler.exe examples/week08_optimization.zara --opt
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week01_symbol_table.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp -o demo01 && ./demo01
```

Windows (MinGW): use `mingw32-make` or compile manually with `g++`.

## 5. Testing
Unit tests in `tests/test_week0X_*.cpp` cover valid and invalid programs per week. Weeks 1-8 all pass (`test_week01..test_week08`).

## 6. Roadmap
Weeks 9-11 pending: OOP code generation, machine code generation, error handling/recovery hardening, final video/report.

## 7. Robustness Improvements (Weeks 1-5)
- Symbol table: typed values, frame size/offset, function signatures, definite-assignment tracking.
- Lexer: regex literal validation, block comments, `< <= >= != .`, char literals, unterminated-literal errors.
- Parser: calls/members/indexing/`new`, standalone `while`, panic-mode recovery with collected errors.
- Bottom-up: comparison precedence + statement-structure validation for conditionals/loops.
- Semantic: call arity/type checks, inheritance validation, Array/Stack indexing rules, uninitialized-use errors.
Per-week details: `docs/week01..week08_*_demonstration.md`.
