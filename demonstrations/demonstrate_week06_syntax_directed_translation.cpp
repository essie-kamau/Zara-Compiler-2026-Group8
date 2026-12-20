// Demonstration: Week 6 Syntax-Directed Translation (synthesized attributes)
#include "../include/sdt.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 6 Demonstration: Syntax-Directed Translation ===\n";
    std::string path="../examples/week06_sdt.zara";
    if(!std::ifstream(path)) path="examples/week06_sdt.zara";
    std::cout<<"--- Source ("<<path<<") ---\n"<<readFile(path)<<"\n";
    auto ast=parseSource(readFile(path));
    SdtGenerator gen;
    auto code=gen.generate(ast);
    std::cout<<"--- Intermediate instructions (synthesized place attributes) ---\n";
    for(auto& line: code) std::cout<<line<<"\n";
    return 0;
}
