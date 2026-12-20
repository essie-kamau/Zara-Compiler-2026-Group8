# Week 8 Demonstration - Code Optimization

## Objective (PDF)
Optimize the intermediate representation: constant folding/propagation, dead code elimination, and loop-invariant code motion (LICM), showing before/after TAC.

## Files
- Implementation: `include/optimizer.h`, `src/optimizer.cpp` (operates on Week 7 `TacInstr` lists)
- Example: `examples/week08_optimization.zara`
- Demonstration: `demonstrations/demonstrate_week08_code_optimization.cpp`
- Tests: `tests/test_week08_optimizer.cpp`
- Also reachable from the compiler: `./zara_compiler.exe examples/week08_optimization.zara --opt`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week08_code_optimization.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp -o demo08 && ./demo08
```

## Optimizations implemented
1. **Constant folding + propagation** (`constantFold`): numeric operands are folded at compile time (`3 * 4 -> 12`, `2 + 12 -> 14`, comparisons -> `0/1`; division by zero is left unfolded). Known constants propagate to later instructions in the same straight-line block; the constant map is invalidated at labels and after jumps, so loop-carried variables (e.g. `i`, `sum`) are never wrongly treated as constants inside a loop.
2. **Dead code elimination** (`deadCodeEliminate`): backward liveness scan removes pure instructions (`=, +, -, *, /, comparisons, index, member`) whose temporary result is never used. Side-effecting instructions (`call, print, ret, goto`, labels) are always kept.
3. **Loop-invariant code motion** (`loopInvariantMotion`): instructions inside a loop whose operands are not assigned in the loop (or are themselves invariant) are moved before the loop header label, so they execute once instead of per iteration.
4. Pipeline (`optimize`): fold -> DCE -> LICM -> DCE.

## Expected output lines
Before:
```
t1 = 3 * 4
t2 = 2 + t1
limit = t2
...
L1:
t3 = i < 10
if_false t3 goto L2
t4 = a * b
p = t4
...
```
After:
```
limit = 14
...
t4 = a * b
p = t4
L1:
t3 = i < 10
if_false t3 goto L2
t5 = sum + p
...
Instruction count: 20 -> 18
```

## Key concepts to explain in video
- Folding removes runtime arithmetic on literals; propagation then lets DCE delete the now-dead temporaries `t1/t2`.
- LICM is safe here because `a` and `b` are never assigned inside the loop; the invariant computation runs once before `L1:`.
- Correctness caveat: constants must not propagate across loop back-edges — the optimizer clears its constant map at labels/jumps.
