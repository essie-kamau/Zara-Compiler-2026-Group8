#pragma once
#include <string>
#include <vector>
#include <memory>
#include <map>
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
    struct MethodInfo {
        std::vector<DataType> params;
        DataType ret;
    };
    std::map<std::string,std::string> classParent_;
    std::map<std::string, std::map<std::string, DataType> > classFields_;
    std::map<std::string, std::map<std::string, std::vector<MethodInfo> > > classMethods_;
    std::map<std::string,std::string> varClass_;
    std::string classOfExpr(const NodePtr& n);
    bool lookupField(const std::string& cls, const std::string& name, DataType& out);
    bool lookupMethods(const std::string& cls, const std::string& name, std::vector<MethodInfo>& out);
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
