#include "../include/semantic.h"
#include <iostream>
#include <cassert>
static std::vector<std::string> errorsFor(const std::string& src){
    auto ast=parseSource(src);
    SemanticAnalyzer sa;
    return sa.analyze(ast);
}
int main(){
    assert(errorsFor("Integer x = 10;").empty());
    assert(!errorsFor("Integer x = 3.14;").empty());
    assert(!errorsFor("y = 5;").empty());
    assert(!errorsFor("function f() -> Integer { return 3.14; }").empty());
    assert(errorsFor("function f(Integer a) -> Integer { return a; }").empty());
    std::cout<<"test_week05_semantic: PASS\n";
    return 0;
}
