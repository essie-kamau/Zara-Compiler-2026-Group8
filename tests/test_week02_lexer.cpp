#include "../include/lexer.h"
#include <iostream>
#include <cassert>
int main(){
    {
        Lexer lx("Integer x = 10;");
        auto t=lx.tokenize();
        assert(lx.errors().empty());
        assert(t.size()==6); // 4 + EOF? Integer x = 10 ; EOF = 6
        assert(t[0].type==TokenType::DATATYPE);
        assert(t[1].type==TokenType::IDENTIFIER);
    }
    {
        Lexer lx("a + b * c");
        auto t=lx.tokenize();
        assert(lx.errors().empty());
        bool hasMul=false; for(auto& x: t) if(x.type==TokenType::MUL) hasMul=true;
        assert(hasMul);
    }
    {
        Lexer lx("Integer x = 10 @;");
        auto t=lx.tokenize();
        assert(!lx.errors().empty());
    }
    {
        Lexer lx("// comment\nFloat y = 2.5;");
        auto t=lx.tokenize();
        assert(lx.errors().empty());
        assert(t[0].value=="Float");
    }
    std::cout<<"test_week02_lexer: PASS\n";
    return 0;
}
