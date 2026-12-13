# Week 1 Demonstration - Symbol Table

## Objective (PDF)
Implement a basic symbol table for Zara supporting Integer, Float, String, Array, Stack. Must support adding, updating, searching, retrieving symbols. Demonstrate with a Zara program containing variable declarations and subprograms.

## Files
- Implementation: `include/symbol_table.h`, `src/symbol_table.cpp`
- Example program: `examples/week01_symbol_table.zara`
- Demonstration: `demonstrations/demonstrate_week01_symbol_table.cpp`
- Tests: `tests/test_week01_symbol_table.cpp`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week01_symbol_table.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp -o demo01 && ./demo01
```

## What the demonstration shows
1. Adds variables of all 5 data types (x:Integer, y:Float, name:String, arr:Array, stk:Stack).
2. Adds function `add` and enters its scope (parameters a, b; local result) - verifies scoped storage.
3. Adds classes Animal/Dog with inheritance - verifies class scopes.
4. Prints full table via `display()`, searches `x` (found), searches `missing` (not found - expected), updates `x` value to 99, verifies duplicate add is rejected.

## Expected output lines
```
=== Week 1 Demonstration: Symbol Table ===
...
Total symbols: 12
Search x -> found
Update x value -> 1
x value after update: 99
Duplicate add x -> rejected (expected)
Search missing -> not found (expected)
```

## Key concepts to explain in video
- Hash-map per scope; scope stack for nesting (global -> function -> class).
- Operations: add (reject duplicates), update, search (walks scope stack outward), retrieve (all / per-scope).

## Improvements implemented
- Typed storage per symbol: `intValue`, `floatValue`, `stringValue`, `arrayValues`, `stackValues`.
- Frame layout: `sizeBytes` and `offset` computed on add; shadowing allowed across scopes, rejected within same scope.
- Function signatures: `paramTypes` stored for arity/type validation (used in Week 5).
- `update(name, Symbol)` patch API in addition to value update; `initialized` tracking for definite-assignment checks.
