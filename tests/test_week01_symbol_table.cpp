#include "../include/symbol_table.h"
#include <iostream>
#include <cassert>
int main(){
    SymbolTable st;
    Symbol s; s.name="x"; s.dataType=DataType::INTEGER; s.kind=SymbolKind::VARIABLE; assert(st.add(s));
    assert(st.search("x")!=nullptr);
    assert(!st.add(s)); // duplicate
    assert(st.update("x","42"));
    assert(st.search("x")->stringValue=="42");
    st.enterScope("f");
    Symbol s2; s2.name="y"; s2.dataType=DataType::FLOAT; s2.scope="f"; assert(st.add(s2));
    assert(st.search("y")!=nullptr);
    st.exitScope();
    assert(st.search("y")==nullptr);
    assert(st.size()==2);
    assert(st.retrieve().size()==2);
    std::cout<<"test_week01_symbol_table: PASS\n";
    return 0;
}
