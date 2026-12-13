#include "../include/codegen.h"
#include "../include/optimizer.h"
#include <iostream>
#include <cassert>
static bool contains(const std::vector<std::string>& v, const std::string& needle){
    for(size_t i=0;i<v.size();i++) if(v[i].find(needle)!=std::string::npos) return true;
    return false;
}
int main(){
    const std::string src =
        "function square(Integer x) -> Integer { return x * x; }"
        "Integer x = 2 + 3;"
        "function unused(Integer q) -> Integer { return q; }"
        "Integer i = 0;"
        "while (i < 10) { x = x + i; i = i + 1; }"
        "Integer s = square(x);"
        "print(s);";
    auto ast=parseSource(src);
    TacGenerator tgen;
    auto tac=tgen.generate(ast);
    MachineCodeGenerator gen;
    auto asmCode=gen.generate(tac);
    assert(contains(asmCode, "mov"));
    assert(contains(asmCode, "add "));
    assert(contains(asmCode, "imul"));
    assert(contains(asmCode, "cmp "));
    assert(contains(asmCode, "je "));
    assert(contains(asmCode, "jmp "));
    assert(contains(asmCode, "call square"));
    assert(contains(asmCode, "call print_int"));
    assert(contains(asmCode, "ret"));
    bool hasLabel=false;
    for(size_t i=0;i<asmCode.size();i++) if(asmCode[i].size()>1 && asmCode[i][asmCode[i].size()-1]==':') hasLabel=true;
    assert(hasLabel);
    // Object creation lowers to a runtime allocation call
    auto ast2=parseSource("class Animal { Integer age; } Animal a = new Animal();");
    auto asm2=gen.generate(tgen.generate(ast2));
    assert(contains(asm2, "call new_object"));
    assert(contains(asm2, "Animal_vtable"));
    std::cout<<"test_week10_codegen: PASS\n";
    return 0;
}
