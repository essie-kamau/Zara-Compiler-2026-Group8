// Demonstration: Week 7 Three-Address Code (TAC)
#include "../include/tac.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 7 Demonstration: Three-Address Code ===\n";
    std::string path="../examples/week07_tac.zara";
    if(!std::ifstream(path)) path="examples/week07_tac.zara";
    std::cout<<"--- Source ("<<path<<") ---\n"<<readFile(path)<<"\n";
    auto ast=parseSource(readFile(path));
    TacGenerator gen;
    auto code=gen.generate(ast);
    std::cout<<"--- TAC quadruples (result = arg1 op arg2) ---\n";
    for(auto& t: code) std::cout<<t.toString()<<"\n";
    return 0;
}
