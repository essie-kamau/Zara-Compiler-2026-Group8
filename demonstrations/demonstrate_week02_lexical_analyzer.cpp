// Demonstration: Week 2 Lexical Analyzer - token recognition and errors
#include "../include/lexer.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 2 Demonstration: Lexical Analyzer ===\n";
    std::string path = "../examples/week02_lexical.zara";
    if(!std::ifstream(path)) path="examples/week02_lexical.zara";
    std::string src=readFile(path);
    Lexer lx(src);
    auto toks=lx.tokenize();
    std::cout<<"Tokens from "<<path<<":\n";
    for(auto& t: toks) std::cout<<"  "<<tokenTypeName(t.type)<<" '"<<t.value<<"' at "<<t.line<<":"<<t.column<<"\n";
    std::cout<<"Errors: "<<(lx.errors().empty()?"none":lx.errors()[0])<<"\n\n";

    std::string bad="Integer x = 10 @;";
    Lexer lx2(bad);
    auto t2=lx2.tokenize();
    std::cout<<"Testing lexical error detection on: "<<bad<<"\n";
    for(auto& e: lx2.errors()) std::cout<<"  "<<e<<"\n";
    return 0;
}
