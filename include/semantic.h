#pragma once
#include <string>
#include <vector>
#include <memory>
#include "parser.h"
#include "symbol_table.h"

class SemanticAnalyzer {
public:
    std::vector<std::string> analyze(const NodePtr& ast);
    SymbolTable& table() { return st_; }
private:
    SymbolTable st_;
    std::vector<std::string> errors_;
    bool hasCurrentReturn_ = false;
    DataType currentReturn_;
    std::string currentClass_;
    void error(const std::string& m);
    void visit(const NodePtr& n);
    void visitProgram(const NodePtr& n);
    void visitVarDecl(const NodePtr& n);
    void visitAssign(const NodePtr& n);
    void visitIf(const NodePtr& n);
    void visitFor(const NodePtr& n);
    void visitDoWhile(const NodePtr& n);
    void visitWhile(const NodePtr& n);
    void visitReturn(const NodePtr& n);
    void visitPrint(const NodePtr& n);
    void visitBlock(const NodePtr& n);
    void visitFunction(const NodePtr& n);
    void visitClass(const NodePtr& n);
    bool exprType(const NodePtr& n, DataType& out);
};
