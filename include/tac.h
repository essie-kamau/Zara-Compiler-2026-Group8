#pragma once
#include <string>
#include <vector>
#include "parser.h"

// Week 7: Three-Address Code (TAC) intermediate representation.
struct TacInstr {
    std::string op;      // "=", "+", "-", "*", "/", ">", "==", "!=", "<", "<=", ">=", "call", "param", "ret", "goto", "ifgoto", "label", "new", "index", "member", "print"
    std::string arg1;
    std::string arg2;
    std::string result;
    std::string toString() const;
};

class TacGenerator {
public:
    std::vector<TacInstr> generate(const NodePtr& ast);
private:
    std::vector<TacInstr> code_;
    int tempCounter_ = 0;
    int labelCounter_ = 0;
    std::string newTemp();
    std::string newLabel();
    std::string expr(const NodePtr& n);
    void stmt(const NodePtr& n);
    void block(const NodePtr& n);
    void emit(const std::string& op, const std::string& a1, const std::string& a2, const std::string& res);
};
