# Week 10 Demonstration - Machine Code Generation

## Objective (PDF)
Generate low-level assembly or machine instructions for arithmetic expressions, control flow, method calls, and object creation. Demonstrate how Zara programs are translated into target instructions.

## Files
- Implementation: `include/codegen.h`, `src/codegen.cpp` (optimized TAC -> x86-64 assembly, Intel syntax)
- Example: `examples/week10_machine_code.zara`
- Demonstration: `demonstrations/demonstrate_week10_machine_code_generation.cpp`
- Tests: `tests/test_week10_codegen.cpp`
- Also reachable from the compiler: `./zara_compiler.exe examples/week10_machine_code.zara --asm`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week10_machine_code_generation.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp -o demo10 && ./demo10
```

## Backend design
- Naive register allocation: names (variables/temporaries) receive registers `rax..r9` in order of first appearance; further names spill to stack slots `[rbp-8], [rbp-16], ...`. Memory-to-memory moves go through `rax`.
- Instruction selection: `mov/add/sub/imul`, `idiv` (with `cqo`) for division, `cmp` + conditional jumps for comparisons (result materialized via scratch register `r10`), `jmp/je/jne` for TAC control flow.
- Calls: arguments moved to `rdi, rsi, rdx, ...`, `call <name>`, result taken from `rax`. `print` becomes `call print_int`; object creation becomes `call new_object` with the Week 9 object size, annotated with its vtable.
- Epilogue: exit syscall (60). Function labels from TAC are emitted verbatim (`square:`).

## Expected output lines
```
square:
mov rbx, rcx
imul rbx, rcx
mov rax, rbx
ret
mov rcx, 14
...
L1:
mov r10, 0
cmp rdx, 10
jl Lcmp1
...
jmp L1
L2:
mov rdi, rcx
call square
...
; new Animal (vtable = Animal_vtable)
mov rdi, Animal_size   ; sizeof(Animal) from Week 9 OOP layout
call new_object
```

## Key concepts to explain in video
- Every TAC instruction maps to a small instruction sequence; control flow is labels + jumps all the way down.
- Register allocation is deliberately simple (first-come registers, then stack slots) — the point is correct lowering, not optimal allocation.
- The output is assembly text for a standard x86-64 assembler/linker (with runtime helpers `print_int`/`new_object`); it is not executed by this teaching compiler.
