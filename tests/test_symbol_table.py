import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from symbol_table import SymbolTable, Symbol, DataType, SymbolKind


def test_add_and_search():
    st = SymbolTable()
    assert st.add(Symbol("x", DataType.INTEGER))
    assert st.search("x") is not None
    assert st.search("x").data_type == DataType.INTEGER


def test_duplicate_rejected():
    st = SymbolTable()
    st.add(Symbol("x", DataType.INTEGER))
    assert not st.add(Symbol("x", DataType.FLOAT))


def test_update():
    st = SymbolTable()
    st.add(Symbol("x", DataType.INTEGER, value=1))
    assert st.update("x", value=2)
    assert st.search("x").value == 2
    assert not st.update("nope", value=1)


def test_scope_hierarchy():
    st = SymbolTable()
    st.add(Symbol("g", DataType.INTEGER, scope="global"))
    st.enter_scope("f")
    st.add(Symbol("l", DataType.INTEGER, scope="f"))
    assert st.search("l") is not None
    assert st.search("g") is not None  # outer visible
    st.exit_scope()
    assert st.search("l") is None  # out of scope


def test_retrieve():
    st = SymbolTable()
    st.add(Symbol("a", DataType.INTEGER))
    st.add(Symbol("b", DataType.FLOAT))
    assert len(st.retrieve()) == 2


def test_contains_and_len():
    st = SymbolTable()
    st.add(Symbol("x", DataType.INTEGER))
    assert "x" in st
    assert len(st) == 1


def test_datatype_from_str():
    assert DataType.from_str("integer") == DataType.INTEGER
    assert DataType.from_str("Stack") == DataType.STACK


if __name__ == "__main__":
    for fn in [test_add_and_search, test_duplicate_rejected, test_update,
               test_scope_hierarchy, test_retrieve, test_contains_and_len,
               test_datatype_from_str]:
        fn()
    print("All tests passed.")
