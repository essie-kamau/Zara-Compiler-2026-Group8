// Demonstration: Week 10 Machine Code Generation (TAC -> x86-64 assembly)
#include "../include/tac.h"
#include "../include/optimizer.h"
#include "../include/codegen.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 10 Demonstration: Machine Code Generation ===\n";
    std::string path="../examples/week10_machine_code.zara";
    if(!std::ifstream(path)) path="examples/week10_machine_code.zara";
    std::cout<<"--- Source ("<<path<<") ---\n"<<readFile(path)<<"\n";
    auto ast=parseSource(readFile(path));
    TacGenerator tgen;
    auto tac=tgen.generate(ast);
    Optimizer opt;
    auto optimized=opt.optimize(tac);
    std::cout<<"--- Optimized TAC ---\n";
    for(size_t i=0;i<optimized.size();i++) std::cout<<optimized[i].toString()<<"\n";
    MachineCodeGenerator gen;
    auto asmCode=gen.generate(optimized);
    std::cout<<"--- Machine code (x86-64 assembly, Intel syntax) ---\n";
    for(size_t i=0;i<asmCode.size();i++) std::cout<<asmCode[i]<<"\n";
    return 0;
}
