#pragma once
#include <string>
#include <vector>
#include "parser.h"

// Week 6: Syntax-Directed Translation.
// Walks the AST carrying synthesized attributes (place, type) and emits
// intermediate instructions (text form) for expressions, loops, subprograms.
class SdtGenerator {
public:
    std::vector<std::string> generate(const NodePtr& ast);
private:
    std::vector<std::string> code_;
    int tempCounter_ = 0;
    int labelCounter_ = 0;
    std::string newTemp();
    std::string newLabel();
    std::string expr(const NodePtr& n);       // returns place attribute
    void stmt(const NodePtr& n);
    void block(const NodePtr& n);
};
