#include "../include/error_handler.h"
#include <iostream>
#include <cassert>
int main(){
    ErrorHandler h;
    // Valid program: no diagnostics
    h.collect("Integer x = 10;\nfunction f(Integer a) -> Integer { return a; }\n");
    assert(!h.hasErrors());
    assert(h.diagnostics().empty());
    assert(h.report().find("No errors")!=std::string::npos);
    // One of each kind; recovery must report all, not stop at the first
    h.collect("Integer x = 3.14;\ny = 5;\nInteger z = ;\n");
    assert(h.hasErrors());
    assert(h.count("Syntax")>=1);
    assert(h.count("Semantic")>=2);
    assert(h.report().find("error(s) found")!=std::string::npos);
    // Lexical error is reported with its phase
    h.collect("String s = \"unterminated;\n");
    assert(h.count("Lexical")>=1);
    // Semantic errors carry formatted positions only when known
    h.collect("Integer a = 1;\nInteger b = a + \"s\";\n");
    assert(h.count("Semantic")>=1);
    bool located=false;
    for(size_t i=0;i<h.diagnostics().size();i++)
        if(h.diagnostics()[i].toString().find("[Semantic]")!=std::string::npos) located=true;
    assert(located);
    std::cout<<"test_week11_errors: PASS\n";
    return 0;
}
