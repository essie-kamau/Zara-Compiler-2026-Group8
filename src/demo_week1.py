"""Demonstration of the Zara symbol table (Week 1)."""

import sys
import os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from symbol_table import SymbolTable, Symbol, DataType, SymbolKind


def build_demo() -> SymbolTable:
    st = SymbolTable()

    # Global variables of every supported data type
    st.add(Symbol("x", DataType.INTEGER, SymbolKind.VARIABLE, scope="global", value=10, line=1))
    st.add(Symbol("y", DataType.FLOAT, SymbolKind.VARIABLE, scope="global", value=3.14, line=2))
    st.add(Symbol("name", DataType.STRING, SymbolKind.VARIABLE, scope="global", value="Zara", line=3))
    st.add(Symbol("arr", DataType.ARRAY, SymbolKind.VARIABLE, scope="global", value=[1, 2, 3], line=4))
    st.add(Symbol("stk", DataType.STACK, SymbolKind.VARIABLE, scope="global", line=5))

    # Function subprogram
    st.add(Symbol("add", DataType.INTEGER, SymbolKind.FUNCTION, scope="global", line=7))
    st.enter_scope("add")
    st.add(Symbol("a", DataType.INTEGER, SymbolKind.PARAMETER, scope="add", line=7))
    st.add(Symbol("b", DataType.INTEGER, SymbolKind.PARAMETER, scope="add", line=7))
    st.add(Symbol("result", DataType.INTEGER, SymbolKind.VARIABLE, scope="add", line=8))
    st.exit_scope()

    # Classes and inheritance
    st.add(Symbol("Animal", DataType.STRING, SymbolKind.CLASS, scope="global", line=12))
    st.enter_scope("Animal")
    st.add(Symbol("species", DataType.STRING, SymbolKind.VARIABLE, scope="Animal", line=13))
    st.add(Symbol("speak", DataType.STRING, SymbolKind.METHOD, scope="Animal", line=14))
    st.exit_scope()

    st.add(Symbol("Dog", DataType.STRING, SymbolKind.CLASS, scope="global", parent_class="Animal", line=18))
    st.enter_scope("Dog")
    st.add(Symbol("speak", DataType.STRING, SymbolKind.METHOD, scope="Dog", line=20))
    st.exit_scope()

    return st


def main() -> None:
    st = build_demo()
    print(st.display())
    print()
    print("Total symbols:", len(st))
    print()

    # Search tests
    for name in ["x", "add", "result", "Dog", "missing"]:
        s = st.search(name)
        print(f"search({name!r}) -> {s}")

    # Update test
    print("\nupdate x value ->", st.update("x", value=99))
    print("x after update:", st.search("x"))

    # Retrieve all
    print("\nAll symbols:")
    for s in st.retrieve():
        print(" ", s)

    # Scope retrieval
    print("\nSymbols in scope 'add':", st.retrieve("add"))


if __name__ == "__main__":
    main()
