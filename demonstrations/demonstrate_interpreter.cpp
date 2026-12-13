// Demonstration: Zara Interpreter (--run) - executes Zara programs end to end
#include "../include/interpreter.h"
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
    auto ast=parseSource(src);
    Interpreter interp;
    auto out=interp.run(ast);
    std::cout<<"Output:\n";
    for(size_t i=0;i<out.size();i++) std::cout<<out[i]<<"\n";
    for(size_t i=0;i<interp.errors().size();i++) std::cout<<"Runtime error: "<<interp.errors()[i]<<"\n";
    std::cout<<"\n";
}

int main(){
    std::cout<<"=== Demonstration: Zara Interpreter ===\n";
    std::string path="../examples/student_example.zara";
    if(!std::ifstream(path)) path="examples/student_example.zara";
    std::cout<<"--- Source ("<<path<<") ---\n"<<readFile(path)<<"\n";
    run("Student example ("+path+")", readFile(path));
    run("Factorial by recursion",
        "function fact(Integer n) -> Integer { if (n <= 1) { return 1; } return n * fact(n - 1); } print(fact(6));");
    run("Division by zero (reported, not a crash)",
        "Integer x = 10; Integer z = 0; print(x / z);");
    return 0;
}
