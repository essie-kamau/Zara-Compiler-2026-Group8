#include "../include/tac.h"
#include <iostream>
#include <cassert>
static bool hasOp(const std::vector<TacInstr>& v, const std::string& op){
    for(size_t i=0;i<v.size();i++) if(v[i].op==op) return true;
    return false;
}
int main(){
    auto ast=parseSource("Integer fact = 1; Integer i = 1; while (i <= 5) { fact = fact * i; i = i + 1; } print(fact);");
    TacGenerator gen;
    auto tac=gen.generate(ast);
    bool mul=false;
    for(size_t i=0;i<tac.size();i++) if(tac[i].op=="*" && tac[i].arg1=="fact" && tac[i].arg2=="i") mul=true;
    assert(mul);
    assert(hasOp(tac,"label"));
    assert(hasOp(tac,"goto"));
    assert(hasOp(tac,"ifgoto"));
    assert(hasOp(tac,"print"));
    bool text=false;
    for(size_t i=0;i<tac.size();i++) if(tac[i].toString().find("= fact * i")!=std::string::npos) text=true;
    assert(text);
    auto ast2=parseSource("function square(Integer x) -> Integer { return x * x; } Integer s = square(4);");
    auto tac2=gen.generate(ast2);
    assert(hasOp(tac2,"call"));
    assert(hasOp(tac2,"ret"));
    std::cout<<"test_week07_tac: PASS\n";
    return 0;
}
