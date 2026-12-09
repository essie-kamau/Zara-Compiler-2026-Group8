"""Demonstration of the Zara lexer (Week 2)."""

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from lexer import lex


def main():
    path = os.path.join(os.path.dirname(__file__), "..", "samples", "week2_demo.zara")
    with open(path, encoding="utf-8") as f:
        source = f.read()
    tokens, errors = lex(source)
    print("TOKENS:")
    for t in tokens:
        print(" ", t)
    print()
    print("ERRORS:", errors if errors else "none")


if __name__ == "__main__":
    main()
