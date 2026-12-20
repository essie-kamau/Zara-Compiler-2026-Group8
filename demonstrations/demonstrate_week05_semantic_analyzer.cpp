// Demonstration: Week 5 Semantic Analyzer - valid and invalid programs
#include "../include/semantic.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}
static void run(const std::string& label, const std::string& src){
    std::cout<<"--- "<<label<<" ---\n";
    try{
        auto ast=parseSource(src);
        SemanticAnalyzer sa;
        auto errs=sa.analyze(ast);
        if(errs.empty()) std::cout<<"Semantic errors: none (OK)\n";
        else { std::cout<<"Semantic errors:\n"; for(auto& e: errs) std::cout<<"  - "<<e<<"\n"; }
        std::cout<<"Symbol table:\n"<<sa.table().display()<<"\n";
    } catch(const std::exception& e){ std::cout<<"Parse/error: "<<e.what()<<"\n"; }
    std::cout<<"\n";
}

int main(){
    std::cout<<"=== Week 5 Demonstration: Semantic Analyzer ===\n";
    std::string vp="../examples/week05_semantic_valid.zara";
    if(!std::ifstream(vp)) vp="examples/week05_semantic_valid.zara";
    std::string ip="../examples/week05_semantic_invalid.zara";
    if(!std::ifstream(ip)) ip="examples/week05_semantic_invalid.zara";
    run("Valid program ("+vp+")", readFile(vp));
    run("Invalid program ("+ip+")", readFile(ip));
    return 0;
}
