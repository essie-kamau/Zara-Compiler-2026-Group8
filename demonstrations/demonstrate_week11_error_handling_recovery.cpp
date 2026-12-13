// Demonstration: Week 11 Error Handling and Recovery (integrated compiler)
#include "../include/error_handler.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string readFile(const std::string& p){
    std::ifstream in(p);
    if(!in){ std::cerr<<"ERROR: cannot open example file '"<<p<<"'. Run from project root or demonstrations folder.\n"; std::exit(1); }
    std::ostringstream o; o<<in.rdbuf(); return o.str();
}

static void run(const std::string& label, const std::string& path){
    std::cout<<"--- "<<label<<" ("<<path<<") ---\n";
    std::cout<<readFile(path)<<"\n";
    ErrorHandler h;
    h.collect(readFile(path));
    std::cout<<"--- Unified diagnostic report ---\n"<<h.report()<<"\n";
}

int main(){
    std::cout<<"=== Week 11 Demonstration: Error Handling and Recovery ===\n";
    std::string bad="../examples/week11_errors.zara";
    if(!std::ifstream(bad)) bad="examples/week11_errors.zara";
    std::string good="../examples/week09_oop.zara";
    if(!std::ifstream(good)) good="examples/week09_oop.zara";
    run("Invalid program (recovered, all errors reported)", bad);
    run("Valid program (fully integrated compiler accepts it)", good);
    return 0;
}
