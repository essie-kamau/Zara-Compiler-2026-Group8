#pragma once
#include "token.h"
#include <vector>
#include <string>

class Lexer {
public:
    explicit Lexer(const std::string& source);
    std::vector<Token> tokenize();
    const std::vector<std::string>& errors() const { return errors_; }
private:
    std::string src_;
    std::vector<std::string> errors_;
    bool isKeyword(const std::string& w) const;
    bool isDatatype(const std::string& w) const;
};
