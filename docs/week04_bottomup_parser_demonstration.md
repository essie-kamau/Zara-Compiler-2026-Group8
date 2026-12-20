# Week 4 Demonstration - Bottom-Up (Shift-Reduce) Parser

## Objective (PDF)
Develop a bottom-up parser using Shift-Reduce or LR techniques. Support arithmetic expressions, conditionals, loops. Demonstrate parsing operations, identify conflicts, explain ambiguity resolution.

## Files
- Implementation: `include/bottomup_parser.h`, `src/bottomup_parser.cpp`
- Example expressions: `examples/week04_bottomup.zara` (a + b * c, (a + b) * c, x - y / z)
- Demonstration: `demonstrations/demonstrate_week04_bottomup_parser.cpp`
- Tests: `tests/test_week04_bottomup.cpp`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week04_bottomup_parser.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp -o demo04 && ./demo04
```

## What the demonstration shows
1. Operator-precedence shift-reduce parsing with explicit trace: SHIFT operand/op/(, REDUCE, ACCEPT.
2. Example `a + b * c`: shifts a, +, b, *; reduces * first (higher precedence) then + -> `(a+(b*c))`.
3. Parentheses force reduction order: `(a + b) * c` -> `((a+b)*c)`.
4. Invalid `a + * b` is rejected (no operand for *).
5. Conflict report: dangling-else Shift/Reduce conflict resolved by shifting (else binds to nearest if); no Reduce/Reduce conflict in expression grammar.

## Expected output lines
```
=== Week 4 Demonstration: Bottom-Up (Shift-Reduce) Parser ===
Expression: a + b * c -> ACCEPTED
  [SHIFT operand] a
  [SHIFT op] +
  [SHIFT operand] b
  [SHIFT op] *
  [SHIFT operand] c
  [REDUCE] *
  [REDUCE] +
  [ACCEPT] (a+(b*c))
...
Parsing conflicts:
  - Shift/Reduce: dangling else resolved by shifting ...
```

## Key concepts to explain in video
- Value stack + operator stack; precedence (*,/ > +,-) and left-associativity decide shift vs reduce.
- Bottom-up: builds structure from leaves upward, unlike top-down prediction.

## Improvements implemented
- Comparison operators (`> < >= <= == !=`) integrated into precedence table (lowest precedence).
- `validateStatementTokens()`: bottom-up structural check for conditionals/loops - balanced `()`/`{}`, `if`/`for`/`while` followed by `(`, `do` followed by `{`, dangling-`else` detection.
