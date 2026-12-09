"""Demonstration of the bottom-up shift-reduce parser (Week 4)."""

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from bottomup_parser import parse_expression, detect_conflicts


def main():
    for expr in ["a + b * c", "(a + b) * c", "x - y / z"]:
        ok, errs, trace = parse_expression(expr)
        print(f"Expression: {expr!r} -> {'ACCEPTED' if ok else 'REJECTED'}")
        for step in trace:
            print("   ", step)
        print()
    print("Conflicts:")
    for c in detect_conflicts():
        print("  -", c)


if __name__ == "__main__":
    main()
