# Extension Demonstration - Zara Interpreter (`--run`)

## Objective
Go beyond emitting assembly: execute Zara programs directly so the language can be run end-to-end (and used as an oracle for optimizer/codegen correctness).

## Files
- Implementation: `include/interpreter.h`, `src/interpreter.cpp` (tree-walking interpreter over the Week 3 AST)
- Example: `examples/student_example.zara` (class + function + for-loop + if/else)
- Demonstration: `demonstrations/demonstrate_interpreter.cpp`
- Tests: `tests/test_interpreter.cpp`
- Compiler mode: `./zara_compiler.exe examples/student_example.zara --run`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_interpreter.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp src/interpreter.cpp -o demointerp && ./demointerp
```

## Semantics implemented
- Scoped environments (global/function/block), numeric promotion (Integer/Float), string literals and `print` formatting.
- Functions with parameters and recursion; methods receive `this`, dispatch walks the inheritance chain (overrides win), inherited fields are initialized on object creation.
- `if/else`, `while`, `do-while`, `for` with an iteration safety cap; arrays/stacks by value with bounds-checked indexing.
- Runtime failures (division by zero, index out of range, missing member, call-depth overflow past 1000 nested calls) are collected in `errors()` and reported — execution stops cleanly instead of crashing. The compiler only runs programs that passed semantic analysis, and `--run` exits 1 when a runtime error occurs.

## Expected output (student example)
```
20
Fail
student record
```
(The loop sums 0+10+20+30+40 = 100, average 20 < 50, so the grade is "Fail".)

## Key concepts to explain in video
- The interpreter walks the same AST the other backends consume, so one front end now has three targets: SDT/TAC text, machine assembly, and direct execution.
- Recursion works because each call pushes a fresh scope; `return` unwinds via an internal signal that restores the scope stack.
