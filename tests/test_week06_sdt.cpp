#include "../include/sdt.h"
#include <iostream>
#include <cassert>
#include <sstream>
static bool contains(const std::vector<std::string>& v, const std::string& needle){
    for(size_t i=0;i<v.size();i++) if(v[i].find(needle)!=std::string::npos) return true;
    return false;
}
int main(){
    auto ast=parseSource("Integer a = 10; Integer b = 3; Integer c = a + b * 2; if (c > 5) { print(c); }");
    SdtGenerator gen;
    auto code=gen.generate(ast);
    assert(contains(code, "t1 = b * 2"));
    assert(contains(code, "c = t2"));
    assert(contains(code, "if "));
    assert(contains(code, "print c"));
    auto ast2=parseSource("Integer s = 0; for (Integer i = 0; i < 3; i = i + 1) { s = s + i; }");
    auto code2=gen.generate(ast2);
    assert(contains(code2, "goto L1"));
    std::cout<<"test_week06_sdt: PASS\n";
    return 0;
}
