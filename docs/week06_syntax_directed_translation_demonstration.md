# Week 6 Demonstration - Syntax-Directed Translation (SDT)

## Objective (PDF)
Use syntax-directed definitions/translations to generate intermediate code: synthesized attributes (e.g. `place`) propagate through the AST and translation rules emit instructions for expressions, control flow, and subprograms.

## Files
- Implementation: `include/sdt.h`, `src/sdt.cpp` (walks the Week 3 AST)
- Example: `examples/week06_sdt.zara`
- Demonstration: `demonstrations/demonstrate_week06_syntax_directed_translation.cpp`
- Tests: `tests/test_week06_sdt.cpp`
- Also reachable from the compiler: `./zara_compiler.exe examples/week06_sdt.zara --sdt`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week06_syntax_directed_translation.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp -o demo06 && ./demo06
```

## What the demonstration shows
1. Expressions: each binary operation gets a fresh temporary (`t1, t2, ...`) — the synthesized `place` attribute of the subexpression.
2. Functions: a label is emitted for `area`, the body is translated, `return` emits the returned place.
3. Calls: arguments are translated first, then `t = call area(width, height)`.
4. Control flow: `if/else` and `for` become conditional/unconditional jumps to fresh labels (`L1, L2, ...`).

## Expected output lines
```
width = 6
height = 4
area:
t1 = w * h
result = t1
return result
t2 = call area(width, height)
t3 = t2 + 10
total = t3
t4 = total > 20
if t4 == 0 goto L1
print total
goto L2
L1:
print 0
L2:
...
```

## Key concepts to explain in video
- Syntax-directed translation = parser actions attached to grammar productions; here implemented directly on the AST (`expr()` returns the synthesized place, `stmt()` emits code).
- Temporaries and labels are generated from counters, guaranteeing uniqueness.
- This is the bridge between the AST (Week 3) and the formal TAC IR (Week 7).
