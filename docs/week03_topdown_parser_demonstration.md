# Week 3 Demonstration - Top-Down (Recursive Descent) Parser

## Objective (PDF)
Implement a recursive descent parser for Zara. Recognize expressions, conditional statements, for loops, do-while loops, subprograms. Test with valid and invalid programs.

## Files
- Implementation: `include/parser.h`, `src/parser.cpp`
- Example program: `examples/week03_topdown.zara`
- Demonstration: `demonstrations/demonstrate_week03_topdown_parser.cpp`
- Tests: `tests/test_week03_parser.cpp`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week03_topdown_parser.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp -o demo03 && ./demo03
```

## What the demonstration shows
1. Parses the valid example (VarDecl x, FunctionDecl add, ForStmt, DoWhileStmt, ClassDecl Animal) - 5 top-level statements.
2. Expression grammar with precedence: equality (==) > relational (>) > additive (+,-) > multiplicative (*,/) > primary (literal/identifier/parens/unary -).
3. Statement forms: if-else, for (init;cond;incr), do-while, return, print, assignment, block, method.
4. Rejection: `Integer x = ;` correctly raises `Expected expression at 1:13 got ';'`.

## Expected output lines
```
=== Week 3 Demonstration: Top-Down (Recursive Descent) Parser ===
Valid program parsed OK. Top-level statements: 5
  kind=1 name=x
  kind=9 name=add
  ...

Testing invalid program: Integer x = ;
Correctly rejected: Expected expression at 1:13 got ';'
```

## Key concepts to explain in video
- One function per grammar non-terminal; LL(1) predictive parsing driven by current token.
- AST node kinds; precedence encoded by call chain (left-recursive grammar rewritten iteratively).

## Improvements implemented
- Postfix expressions: function calls `f(args)`, method calls `obj.m(args)`, member access `obj.field`, array/stack indexing `a[i]`, object creation `new C(...)`.
- Standalone `while (cond) { ... }` statement in addition to do-while.
- Relational operators `< <= >= !=` alongside `> ==`.
- Error recovery: panic-mode `synchronize()` to next `;`/`}`, errors collected (`Parser::errors()`); `parseSource` reports first error. Progress guard prevents recovery loops.
