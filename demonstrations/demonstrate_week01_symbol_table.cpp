// Demonstration: Week 1 Symbol Table - add, update, search, retrieve
#include "../include/symbol_table.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 1 Demonstration: Symbol Table ===\n";
    std::string path = "../examples/week01_symbol_table.zara";
    if(!std::ifstream(path)) path = "examples/week01_symbol_table.zara";
    std::cout<<"Reading example: "<<path<<"\n";
    std::cout<<readFile(path)<<"\n";

    SymbolTable st;
    auto addVar=[&](const char* n, DataType t, int line){
        Symbol s; s.name=n; s.dataType=t; s.kind=SymbolKind::VARIABLE; s.scope="global"; s.line=line; return st.add(s);
    };
    addVar("x",DataType::INTEGER,1);
    addVar("y",DataType::FLOAT,2);
    addVar("name",DataType::STRING,3);
    addVar("arr",DataType::ARRAY,4);
    addVar("stk",DataType::STACK,5);

    Symbol fn; fn.name="add"; fn.dataType=DataType::INTEGER; fn.kind=SymbolKind::FUNCTION; fn.scope="global"; st.add(fn);
    st.enterScope("add");
    Symbol p1; p1.name="a"; p1.dataType=DataType::INTEGER; p1.kind=SymbolKind::PARAMETER; p1.scope="add"; st.add(p1);
    Symbol p2; p2.name="b"; p2.dataType=DataType::INTEGER; p2.kind=SymbolKind::PARAMETER; p2.scope="add"; st.add(p2);
    Symbol r; r.name="result"; r.dataType=DataType::INTEGER; r.kind=SymbolKind::VARIABLE; r.scope="add"; st.add(r);
    st.exitScope();

    Symbol animal; animal.name="Animal"; animal.dataType=DataType::STRING; animal.kind=SymbolKind::CLASS; st.add(animal);
    st.enterScope("Animal");
    Symbol sp; sp.name="species"; sp.dataType=DataType::STRING; sp.scope="Animal"; st.add(sp);
    st.exitScope();

    Symbol dog; dog.name="Dog"; dog.dataType=DataType::STRING; dog.kind=SymbolKind::CLASS; dog.hasParent=true; dog.parentClass="Animal"; st.add(dog);

    std::cout<<st.display()<<"\n";
    std::cout<<"Total symbols: "<<st.size()<<"\n";
    std::cout<<"Search x -> "<<(st.search("x")? "found":"missing")<<"\n";
    std::cout<<"Update x value -> "<<st.update("x","99")<<"\n";
    if(auto* s=st.search("x")) std::cout<<"x value after update: "<<s->stringValue<<"\n";
    std::cout<<"Duplicate add x -> "<<(st.add(st.retrieve()[0])?"FAIL":"rejected (expected)")<<"\n";
    std::cout<<"Search missing -> "<<(st.search("missing")? "FAIL":"not found (expected)")<<"\n";
    return 0;
}
