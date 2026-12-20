// Demonstration: Week 8 TAC Optimization (constant folding, dead code elimination, LICM)
#include "../include/tac.h"
#include "../include/optimizer.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

int main(){
    std::cout<<"=== Week 8 Demonstration: Code Optimization ===\n";
    std::string path="../examples/week08_optimization.zara";
    if(!std::ifstream(path)) path="examples/week08_optimization.zara";
    std::cout<<"--- Source ("<<path<<") ---\n"<<readFile(path)<<"\n";
    auto ast=parseSource(readFile(path));
    TacGenerator gen;
    auto tac=gen.generate(ast);
    std::cout<<"--- TAC before optimization ---\n";
    for(auto& t: tac) std::cout<<t.toString()<<"\n";
    Optimizer opt;
    auto optimized=opt.optimize(tac);
    std::cout<<"--- TAC after optimization (constant folding + DCE + LICM) ---\n";
    for(auto& t: optimized) std::cout<<t.toString()<<"\n";
    std::cout<<"Instruction count: "<<tac.size()<<" -> "<<optimized.size()<<"\n";
    return 0;
}
