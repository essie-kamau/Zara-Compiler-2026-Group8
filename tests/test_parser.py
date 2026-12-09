import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from parser import parse_source, ParseError


def test_valid_program():
    src = "Integer x = 10; if (x > 5) { print(x); } else { print(0); }"
    ast = parse_source(src)
    assert len(ast.statements) == 2


def test_function():
    src = "function add(Integer a, Integer b) -> Integer { return a + b; }"
    ast = parse_source(src)
    assert len(ast.statements) == 1


def test_for_loop():
    src = "for (Integer i = 0; i > -1; i = i + 1) { print(i); }"
    ast = parse_source(src)
    assert len(ast.statements) == 1


def test_do_while():
    src = "do { x = x - 1; } while (x > 0);"
    ast = parse_source(src)
    assert len(ast.statements) == 1


def test_class():
    src = "class Dog inherits Animal { method speak() { print(\"woof\"); } }"
    ast = parse_source(src)
    assert len(ast.statements) == 1


def test_invalid():
    try:
        parse_source("Integer x = ;")
        assert False, "expected error"
    except ParseError:
        pass


if __name__ == "__main__":
    for fn in [test_valid_program, test_function, test_for_loop, test_do_while, test_class, test_invalid]:
        fn()
    print("All week3 tests passed.")
