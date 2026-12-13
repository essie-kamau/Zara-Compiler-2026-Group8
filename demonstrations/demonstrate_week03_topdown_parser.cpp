// Demonstration: Week 3 Top-Down Parsing - recursive descent parser
#include "../include/parser.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 3 Demonstration: Top-Down (Recursive Descent) Parser ===\n";
    std::string validPath="../examples/week03_topdown.zara";
    if(!std::ifstream(validPath)) validPath="examples/week03_topdown.zara";
    std::string src=readFile(validPath);
    try{
        auto ast=parseSource(src);
        std::cout<<"Valid program parsed OK. Top-level statements: "<<ast->statements.size()<<"\n";
        for(auto& s: ast->statements) std::cout<<"  kind="<<(int)s->kind<<" name="<<s->name<<"\n";
    } catch(const std::exception& e){ std::cout<<"FAIL: "<<e.what()<<"\n"; return 1; }

    std::cout<<"\nTesting invalid program: Integer x = ;\n";
    try{
        parseSource("Integer x = ;");
        std::cout<<"FAIL: should have thrown\n"; return 1;
    } catch(const std::exception& e){ std::cout<<"Correctly rejected: "<<e.what()<<"\n"; }
    return 0;
}
