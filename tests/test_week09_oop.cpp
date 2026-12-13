#include "../include/oop.h"
#include "../include/semantic.h"
#include <iostream>
#include <cassert>
static bool contains(const std::vector<std::string>& v, const std::string& needle){
    for(size_t i=0;i<v.size();i++) if(v[i].find(needle)!=std::string::npos) return true;
    return false;
}
static std::vector<std::string> errorsFor(const std::string& src){
    auto ast=parseSource(src);
    SemanticAnalyzer sa;
    return sa.analyze(ast);
}
int main(){
    const std::string src =
        "class Animal { String species; Integer age; method speak() { print(\"...\"); } }"
        "class Dog inherits Animal { String breed; method speak() { print(\"woof\"); } }"
        "Dog d = new Dog();"
        "print(d.breed); print(d.species); print(d.speak());";
    assert(errorsFor(src).empty());
    auto ast=parseSource(src);
    OopCodeGenerator gen;
    auto code=gen.generate(ast);
    assert(contains(code, "struct Dog"));
    assert(contains(code, "Dog_vtable"));
    assert(contains(code, "overrides Animal::speak"));
    assert(contains(code, "d = new Dog()"));
    assert(contains(code, "virtual dispatch"));
    assert(contains(code, "// offset 16")); // breed after Animal base (2 fields x 8)
    // Overloading: same name, different parameter types -> mangled names
    const std::string over =
        "class Calc { method add(Integer a, Integer b) { print(a); } method add(Float a, Float b) { print(a); } }";
    auto ast2=parseSource(over);
    auto code2=gen.generate(ast2);
    assert(contains(code2, "add__I_I"));
    assert(contains(code2, "add__F_F"));
    std::cout<<"test_week09_oop: PASS\n";
    return 0;
}
