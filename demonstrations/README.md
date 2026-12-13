# Zara Compiler Demonstrations

Each demonstration is a standalone C++ program that reads a real example from `examples/` and exercises one compiler phase. Run from the project root.

| Week | Demonstration program | Example input | Documentation | Phase |
|------|----------------------|---------------|---------------|-------|
| 1 | `demonstrate_week01_symbol_table.cpp` | `examples/week01_symbol_table.zara` | `docs/week01_symbol_table_demonstration.md` | Symbol table |
| 2 | `demonstrate_week02_lexical_analyzer.cpp` | `examples/week02_lexical.zara` | `docs/week02_lexical_analyzer_demonstration.md` | Lexical analysis |
| 3 | `demonstrate_week03_topdown_parser.cpp` | `examples/week03_topdown.zara` | `docs/week03_topdown_parser_demonstration.md` | Top-down parsing |
| 4 | `demonstrate_week04_bottomup_parser.cpp` | `examples/week04_bottomup.zara` | `docs/week04_bottomup_parser_demonstration.md` | Bottom-up parsing |
| 5 | `demonstrate_week05_semantic_analyzer.cpp` | `examples/week05_semantic_valid/invalid.zara` | `docs/week05_semantic_analyzer_demonstration.md` | Semantic analysis |
| 6 | `demonstrate_week06_syntax_directed_translation.cpp` | `examples/week06_sdt.zara` | `docs/week06_syntax_directed_translation_demonstration.md` | Syntax-directed translation |
| 7 | `demonstrate_week07_three_address_code.cpp` | `examples/week07_tac.zara` | `docs/week07_three_address_code_demonstration.md` | Three-address code |
| 8 | `demonstrate_week08_code_optimization.cpp` | `examples/week08_optimization.zara` | `docs/week08_code_optimization_demonstration.md` | Code optimization |
| 9 | `demonstrate_week09_object_oriented_code.cpp` | `examples/week09_oop.zara` | `docs/week09_object_oriented_code_demonstration.md` | Object-oriented code |
| 10 | `demonstrate_week10_machine_code_generation.cpp` | `examples/week10_machine_code.zara` | `docs/week10_machine_code_generation_demonstration.md` | Machine code generation |
| 11 | `demonstrate_week11_error_handling_recovery.cpp` | `examples/week11_errors.zara`, `examples/week09_oop.zara` | `docs/week11_error_handling_recovery_demonstration.md` | Error handling and recovery |
| Extension | `demonstrate_interpreter.cpp` | `examples/student_example.zara` | `docs/interpreter_demonstration.md` | Interpreter (`--run`) |

## Build (example for Week 1)
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week01_symbol_table.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp src/interpreter.cpp -o demo01 && ./demo01
```
Substitute the demonstration file and output name for other weeks. All demonstrations exit with a clear error if the example file cannot be found.
