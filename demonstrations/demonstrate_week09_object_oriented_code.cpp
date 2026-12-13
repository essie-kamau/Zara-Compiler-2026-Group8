// Demonstration: Week 9 Object-Oriented Code Generation
#include "../include/oop.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 9 Demonstration: Object-Oriented Code ===\n";
    std::string path="../examples/week09_oop.zara";
    if(!std::ifstream(path)) path="examples/week09_oop.zara";
    std::cout<<"--- Source ("<<path<<") ---\n"<<readFile(path)<<"\n";
    auto ast=parseSource(readFile(path));
    OopCodeGenerator gen;
    auto code=gen.generate(ast);
    std::cout<<"--- OOP intermediate code (structs, field offsets, vtables, virtual calls) ---\n";
    for(size_t i=0;i<code.size();i++) std::cout<<code[i]<<"\n";
    return 0;
}
