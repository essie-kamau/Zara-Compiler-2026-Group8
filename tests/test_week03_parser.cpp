#include "../include/parser.h"
#include <iostream>
#include <cassert>
int main(){
    auto ok=[](){ try{ parseSource("Integer x = 10;"); return true; } catch(...){ return false; } };
    assert(ok());
    assert([](){ try{ parseSource("function f(Integer a) -> Integer { return a; }"); return true; } catch(...){ return false; } }());
    assert([](){ try{ parseSource("for (Integer i = 0; i > -1; i = i + 1) { print(i); }"); return true; } catch(...){ return false; } }());
    bool bad=false;
    try{ parseSource("Integer x = ;"); } catch(...){ bad=true; }
    assert(bad);
    std::cout<<"test_week03_parser: PASS\n";
    return 0;
}
