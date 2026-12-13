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

### Week 9 - Object-Oriented Code (`include/oop.h`, `src/oop.cpp`)
Lowers classes to structs with field offsets (base subobject first for inheritance), per-class vtables (overrides keep the parent slot; overloaded methods are name-mangled, e.g. `add__I_I`), virtual method-call annotation, and object creation with vtable/size info. Semantic analysis resolves fields/methods through the inheritance hierarchy and supports class-typed variables (`Dog d = new Dog();`). Demonstrated by `demonstrations/demonstrate_week09_object_oriented_code.cpp` with `examples/week09_oop.zara`; also `./zara_compiler.exe examples/week09_oop.zara --oop`.

### Week 10 - Machine Code Generation (`include/codegen.h`, `src/codegen.cpp`)
Lowers optimized TAC to x86-64 assembly (Intel syntax): naive register allocation (rax-r9, then stack slots), arithmetic (`add/sub/imul/idiv`), comparisons via `cmp`+conditional jumps, labels/jumps for control flow, argument registers + `call` for functions, `new_object` for object creation, `print_int` for output. Demonstrated by `demonstrations/demonstrate_week10_machine_code_generation.cpp` with `examples/week10_machine_code.zara`; also `./zara_compiler.exe examples/week10_machine_code.zara --asm`.

### Week 11 - Error Handling and Recovery (`include/error_handler.h`, `src/error_handler.cpp`)
Unified diagnostics across lexical (positioned messages, continue at next line), syntax (panic-mode `synchronize()` recovery with progress guards), and semantic (accumulates all errors) phases; `--diag` mode prints the per-phase report and exits non-zero on errors. Demonstrated by `demonstrations/demonstrate_week11_error_handling_recovery.cpp` with `examples/week11_errors.zara` and the valid `examples/week09_oop.zara`.

## 4. Build and Run

```bash
g++ -std=c++11 -Iinclude src/main.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp src/interpreter.cpp -o zara_compiler.exe
./zara_compiler.exe examples/week03_topdown.zara
./zara_compiler.exe examples/week06_sdt.zara --sdt
./zara_compiler.exe examples/week07_tac.zara --tac
./zara_compiler.exe examples/week08_optimization.zara --opt
./zara_compiler.exe examples/week09_oop.zara --oop
./zara_compiler.exe examples/week10_machine_code.zara --asm
./zara_compiler.exe examples/week11_errors.zara --diag
./zara_compiler.exe examples/student_example.zara --run
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week01_symbol_table.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp -o demo01 && ./demo01
```

Windows (MinGW): use `mingw32-make` or compile manually with `g++`.

## 5. Testing
Unit tests in `tests/test_week0X_*.cpp` cover valid and invalid programs per week. Weeks 1-11 all pass (`test_week01..test_week11`).

## 6. Roadmap / Final Deliverables
Weeks 1-11 implemented. Remaining submission items owned by the group:
1. GitHub Repository Link - publish this folder (all five members contributing).
2. YouTube Video Link - record the <=15 minute group presentation using the per-week demonstrations.
3. Project Documentation - `README.md` (setup, execution, features).
4. Technical Report - this document (`docs/DESIGN_AND_DOCUMENTATION.md`) plus per-week docs.
5. Sample Programs - `examples/week01..week11_*.zara` (including the intentional errors in `examples/week11_errors.zara`).

## 7. Robustness Improvements (Weeks 1-5)
- Symbol table: typed values, frame size/offset, function signatures, definite-assignment tracking.
- Lexer: regex literal validation, block comments, `< <= >= != .`, char literals, unterminated-literal errors.
- Parser: calls/members/indexing/`new`, standalone `while`, panic-mode recovery with collected errors.
- Bottom-up: comparison precedence + statement-structure validation for conditionals/loops.
- Semantic: call arity/type checks, inheritance validation, Array/Stack indexing rules, uninitialized-use errors.
Per-week details: `docs/week01..week11_*_demonstration.md`.

## 8. Weeks 9-11 Notes
- OOP: class-typed declarations (`Dog d = new Dog();`) parse as declarations; semantic member/method resolution walks the inheritance chain and picks overloads by arity/types.
- Machine code: teaching backend (naive allocation); assembly is emitted text for an x86-64 assembler with `print_int`/`new_object` runtime helpers, not executed in-process.
- Errors: `--diag` never stops at the first error; syntax recovery resynchronizes at `;`/`}` with a progress guard.

## 9. Extension: Interpreter (`--run`)
`include/interpreter.h`, `src/interpreter.cpp`: tree-walking interpreter over the AST (scoped envs, recursion, methods with `this` and inheritance dispatch, bounds-checked indexing, loop iteration cap, collected runtime errors). `./zara_compiler.exe examples/student_example.zara --run` prints `20 / Fail / student record`. Demo: `demonstrations/demonstrate_interpreter.cpp`; tests: `tests/test_interpreter.cpp` (PASS). Docs: `docs/interpreter_demonstration.md`.
