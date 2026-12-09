"""Demonstration of semantic analyzer (Week 5)."""

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from semantic import analyze


def main():
    path = os.path.join(os.path.dirname(__file__), "..", "samples", "week5_demo.zara")
    with open(path, encoding="utf-8") as f:
        source = f.read()
    ast, sa, errs = analyze(source)
    print("Semantic errors:")
    if errs:
        for e in errs:
            print("  -", e)
    else:
        print("  none")
    print("Symbol table:")
    print(sa.st.display())


if __name__ == "__main__":
    main()
