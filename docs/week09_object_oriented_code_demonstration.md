# Week 9 Demonstration - Object-Oriented Code

## Objective (PDF)
Extend the Zara compiler to support classes, inheritance, objects, and methods. Demonstrate class hierarchies and either method overloading or inheritance. Test object creation and method calls.

## Files
- Implementation: `include/oop.h`, `src/oop.cpp` (AST -> OOP intermediate code); supporting semantic work in `src/semantic.cpp` (class member resolution through the inheritance chain)
- Example: `examples/week09_oop.zara` (Animal/Dog inheritance with overriding `speak`)
- Demonstration: `demonstrations/demonstrate_week09_object_oriented_code.cpp`
- Tests: `tests/test_week09_oop.cpp`
- Also reachable from the compiler: `./zara_compiler.exe examples/week09_oop.zara --oop`

## How to run
```bash
g++ -std=c++11 -Iinclude demonstrations/demonstrate_week09_object_oriented_code.cpp src/lexer.cpp src/symbol_table.cpp src/parser.cpp src/bottomup_parser.cpp src/semantic.cpp src/sdt.cpp src/tac.cpp src/optimizer.cpp src/oop.cpp src/codegen.cpp src/error_handler.cpp -o demo09 && ./demo09
```

## What the demonstration shows
1. **Class layout**: each class becomes a struct; fields get byte offsets (8 bytes each). `Dog` embeds its `Animal` base at offset 0, so `breed` lands at offset 16 and total size is 24.
2. **Vtables**: one vtable per class. `speak` overrides `Animal::speak` and keeps slot 0; new method `fetch` takes slot 1. `Dog_vtable = {Dog_speak, Dog_fetch}`.
3. **Object creation**: `d = new Dog(); // vtable = Dog_vtable, size 24`.
4. **Field access**: `d.breed // offset 16`, inherited `d.species // offset 0`.
5. **Virtual calls**: `d.speak()` is annotated as dispatch via the vtable.
6. **Overloading** (generator-level, covered by the test): same-name methods with different parameter types are name-mangled, e.g. `add__I_I` vs `add__F_F`.

## Expected output lines
```
struct Dog {
  Animal base;            // offset 0, size 16
  String breed;   // offset 16
  void speak();   // vtable slot 0 (overrides Animal::speak)
  void fetch();   // vtable slot 1
};
Dog_vtable = {Dog_speak, Dog_fetch };
...
d = new Dog();   // vtable = Dog_vtable, size 24
t1 = d.breed   // offset 16
t4 = d.speak();   // virtual dispatch via vtable
```

## Key concepts to explain in video
- Layout decides offsets before code is generated; inheritance = base subobject first, then new fields.
- Overriding reuses the parent's vtable slot, so callers dispatch through the object's actual class.
- Semantic analysis resolves members by walking the class hierarchy (fields and method overload sets), so `d.species` type-checks as an inherited member.
