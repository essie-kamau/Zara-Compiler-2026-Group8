import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from bottomup_parser import parse_expression


def test_accepted():
    for e in ["a + b", "a * b + c", "(a + b) * c", "x - y / z"]:
        ok, errs, trace = parse_expression(e)
        assert ok, e


def test_rejected():
    ok, errs, trace = parse_expression("a + * b")
    assert not ok


if __name__ == "__main__":
    test_accepted()
    test_rejected()
    print("All week4 tests passed.")
