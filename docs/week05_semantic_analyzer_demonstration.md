# Week 5 Demonstration - Semantic Analyzer

## Objective (PDF)
Implement semantic analysis: type checking, scope management, function/method validation, array and stack type consistency. Test with correct and incorrect constructs.

## Files
- Implementation: `include/semantic.h`, `src/semantic.cpp` (uses Week 1 symbol table + Week 3 AST)
- Valid example: `examples/week05_semantic_valid.zara`
- Invalid example: `examples/week05_semantic_invalid.zara`
- Demonstration: `demonstrations/demonstrate_week05_semantic_analyzer.cpp`
- Tests: `tests/test_week05_semantic.cpp`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week05_semantic_analyzer.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp -o demo05 && ./demo05
```

## What the demonstration shows
1. Valid program: no semantic errors; symbol table shows global (x, y, add, Animal), function scope (a, b, result), class scope (species).
2. Scope management: enters function/class scopes, exits after body; undeclared/out-of-scope uses flagged.
3. Type checking: declaration/assignment type match, numeric promotion (Integer+Float -> Float), return-type match, condition must be Integer/Float.
4. Invalid program errors (expected):
   - `Type mismatch in declaration of x: Integer vs Float`
   - `Undeclared variable: y`
   - `Return type mismatch: expected Integer, got Float`

## Expected output lines
```
--- Valid program (examples/week05_semantic_valid.zara) ---
Semantic errors: none (OK)
...
--- Invalid program (examples/week05_semantic_invalid.zara) ---
Semantic errors:
  - Type mismatch in declaration of x: Integer vs Float
  - Undeclared variable: y
  - Return type mismatch: expected Integer, got Float
```

## Key concepts to explain in video
- AST walker combined with scoped symbol table; synthesized expression types propagate upward.
- Distinguishes syntax (shape) from semantics (meaning): parses fine but fails type/scope rules.

## Improvements implemented
- Call validation: function/method arity and argument-type checks against stored `paramTypes`; return type from callee signature.
- Method resolution: members looked up through class scopes; `inherits` parent must be a declared class (inheritance chain validated).
- Array/Stack consistency: indexing requires Array/Stack base and Integer index.
- Object creation: `new C(...)` requires declared class C.
- Definite assignment: use of uninitialized variable reported; assignment marks variable initialized.
- `while` conditions type-checked like other loops.
