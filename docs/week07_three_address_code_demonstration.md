# Week 7 Demonstration - Three-Address Code (TAC)

## Objective (PDF)
Generate intermediate representation (IR) as three-address code: each instruction has at most one operator and three operands (`result = arg1 op arg2`), with explicit labels and jumps for control flow.

## Files
- Implementation: `include/tac.h`, `src/tac.cpp` (`TacInstr {op, arg1, arg2, result}`)
- Example: `examples/week07_tac.zara`
- Demonstration: `demonstrations/demonstrate_week07_three_address_code.cpp`
- Tests: `tests/test_week07_tac.cpp`
- Also reachable from the compiler: `./zara_compiler.exe examples/week07_tac.zara --tac`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week07_three_address_code.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp -o demo07 && ./demo07
```

## What the demonstration shows
1. Quadruples: `t2 = fact * i` then `fact = t2` — one operation per instruction.
2. Control flow: `while` becomes a header label, a conditional jump (`if_false t1 goto L2`), body, and a back-edge `goto L1`.
3. Subprograms: function label (`square:`), `return t4`, call instruction capturing argument places (`t5 = call square(n)`).
4. Extended forms: `index` (`t = a[i]`), `member` (`t = o.x`), `new` (`t = new C()`), `print`, `ret`.

## Expected output lines
```
n = 5
fact = 1
i = 1
L1:
t1 = i <= n
if_false t1 goto L2
t2 = fact * i
fact = t2
t3 = i + 1
i = t3
goto L1
L2:
print fact
square:
t4 = x * x
return t4
t5 = call square(n)
...
```

## Key concepts to explain in video
- TAC is machine-independent, flat (no nested expressions), and easy to optimize (Week 8) and lower to assembly (Weeks 9-10).
- Labels/jumps replace structured control flow (if/while/for/do-while) uniformly.
- The `TacInstr` struct keeps operands separate, so optimizers can inspect/rewrite instructions without reparsing text.
