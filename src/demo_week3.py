"""Demonstration of the Zara recursive descent parser (Week 3)."""

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from parser import parse_source


def main():
    path = os.path.join(os.path.dirname(__file__), "..", "samples", "week3_demo.zara")
    with open(path, encoding="utf-8") as f:
        source = f.read()
    ast = parse_source(source)
    print("Parsed successfully. Top-level statements:", len(ast.statements))
    for s in ast.statements:
        print(" ", type(s).__name__, getattr(s, "name", ""))


if __name__ == "__main__":
    main()
