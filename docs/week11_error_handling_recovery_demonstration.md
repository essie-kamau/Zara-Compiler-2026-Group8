# Week 11 Demonstration - Error Handling and Recovery

## Objective (PDF)
Implement lexical, syntax, and semantic error handling. Provide meaningful error messages and appropriate recovery mechanisms. Test the compiler using Zara programs containing errors and demonstrate the fully integrated compiler.

## Files
- Implementation: `include/error_handler.h`, `src/error_handler.cpp` (unified diagnostics over lexer + recovering parser + semantic analyzer)
- Examples: `examples/week11_errors.zara` (invalid), `examples/week09_oop.zara` (valid, integrated end-to-end)
- Demonstration: `demonstrations/demonstrate_week11_error_handling_recovery.cpp`
- Tests: `tests/test_week11_errors.cpp`
- Compiler mode: `./zara_compiler.exe examples/week11_errors.zara --diag` (exit code 1 when errors are found)

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week11_error_handling_recovery.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp -o demo11 && ./demo11
```

## Recovery mechanisms (per phase)
- **Lexical**: unterminated string/char literal and unterminated block comment are reported with line/column; scanning continues at the next line.
- **Syntax**: panic-mode recovery — `synchronize()` skips to the next `;` or `}` — plus a progress guard in `parse()`/`parseBlock()` so recovery can never loop forever. Parsing continues with the following statements.
- **Semantic**: the analyzer accumulates all errors (type mismatch, undeclared identifier, arity, uninitialized use, missing member, ...) on the recovered AST instead of stopping at the first.

## Unified report
`ErrorHandler::collect(source)` runs all three phases and returns `Diagnostic`s (phase, line/column when known, message). `report()` prints every diagnostic plus a per-phase summary.

## Expected output lines
```
ERROR [Lexical] at 7:12: Lexical error at 7:12: unterminated string literal
ERROR [Syntax] at 6:13: Expected expression at 6:13 got ';'
ERROR [Syntax] at 7:12: Expected expression at 7:12 got '"'
ERROR [Semantic]: Type mismatch in declaration of x: Integer vs Float
ERROR [Semantic]: Undeclared variable: y
5 error(s) found (Lexical: 1, Syntax: 2, Semantic: 2)
```

## Key concepts to explain in video
- Recovery goal: report as many independent errors as possible in one run, each with phase and position.
- The integrated compiler (`./zara_compiler.exe <file> [--sdt|--tac|--opt|--oop|--asm]`) runs Weeks 1-10 end to end; `--diag` selects the unified Week 11 report.
- The valid Week 9 program passes every phase (`No errors found.`), showing the compiler accepts complete object-oriented Zara programs.
