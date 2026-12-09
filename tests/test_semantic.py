import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from semantic import analyze


def test_valid():
    src = "Integer x = 10; Float y = x + 1.5; function f(Integer a) -> Integer { return a; }"
    ast, sa, errs = analyze(src)
    assert errs == [], errs


def test_type_mismatch():
    src = "Integer x = 3.14;"
    ast, sa, errs = analyze(src)
    assert len(errs) >= 1


def test_undeclared():
    src = "x = 5;"
    ast, sa, errs = analyze(src)
    assert len(errs) >= 1


def test_return_mismatch():
    src = "function f() -> Integer { return 3.14; }"
    ast, sa, errs = analyze(src)
    assert len(errs) >= 1


if __name__ == "__main__":
    for fn in [test_valid, test_type_mismatch, test_undeclared, test_return_mismatch]:
        fn()
    print("All week5 tests passed.")
