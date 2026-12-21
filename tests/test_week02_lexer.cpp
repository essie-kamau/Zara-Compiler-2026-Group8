#include "../include/lexer.h"

#include <cassert>
#include <iostream>

int main() {
    {
        Lexer lx("Integer x = 10;");
        auto t = lx.tokenize();

        assert(lx.errors().empty());
        assert(t.size() == 6); // Integer x = 10 ; EOF = 6 tokens
        assert(t[0].type == TokenType::DATATYPE);
        assert(t[1].type == TokenType::IDENTIFIER);
    }

    {
        Lexer lx("a + b * c");
        auto t = lx.tokenize();

        assert(lx.errors().empty());

        bool hasMul = false;
        for (auto& x : t) {
            if (x.type == TokenType::MUL) {
                hasMul = true;
            }
        }
        assert(hasMul);
    }

    {
        Lexer lx("Integer x = 10 @;");
        auto t = lx.tokenize();

        assert(!lx.errors().empty());
    }

    {
        Lexer lx("// comment\nFloat y = 2.5;");
        auto t = lx.tokenize();

        assert(lx.errors().empty());
        assert(t[0].value == "Float");
    }

    {
        Lexer lx("Float marks = 85.5;");
        auto t = lx.tokenize();

        assert(lx.errors().empty());
        assert(t.size() == 6);

        assert(t[0].type == TokenType::DATATYPE);
        assert(t[0].value == "Float");

        assert(t[1].type == TokenType::IDENTIFIER);
        assert(t[1].value == "marks");

        assert(t[2].type == TokenType::ASSIGN);

        assert(t[3].type == TokenType::FLOAT_LITERAL);
        assert(t[3].value == "85.5");

        assert(t[4].type == TokenType::SEMICOLON);
        assert(t[5].type == TokenType::EOF_TOKEN);
    }

    {
        Lexer lx("Integer x = 10;\nFloat y = 2.5;");
        auto t = lx.tokenize();

        assert(lx.errors().empty());
        assert(t.size() == 11);

        // Check first line
        assert(t[0].line == 1);
        assert(t[0].column == 1);

        // Check second line
        assert(t[5].line == 2);
        assert(t[5].column == 1);

        // Check identifier position
        assert(t[6].line == 2);
        assert(t[6].column == 7);

        // Check floating-point literal position
        assert(t[8].line == 2);
        assert(t[8].column == 11);

        // Check EOF position
        assert(t[10].line == 2);
        assert(t[10].column == 15);
    }

    {
        std::string source = "Integer x = 10; // end comment";
        Lexer lx(source);
        auto t = lx.tokenize();

        assert(lx.errors().empty());
        assert(t.back().type == TokenType::EOF_TOKEN);
        assert(t.back().line == 1);
        assert(static_cast<std::string::size_type>(t.back().column)
       == source.length() + 1);
    }

    std::cout << "test_week02_lexer: PASS\n";
    return 0;
}
