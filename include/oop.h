#pragma once
#include <string>
#include <vector>
#include <map>
#include "parser.h"

// Week 9: Object-oriented code generation.
// Lowers Zara classes (fields, inheritance, overriding/overloading,
// methods) to a structured OOP intermediate form with field offsets
// and per-class vtables. Object creation and virtual method calls
// are annotated with the dispatch information a backend needs.
class OopCodeGenerator {
public:
    std::vector<std::string> generate(const NodePtr& ast);
private:
    struct MethodSig {
        std::string name, ret, mangled, definingClass;
        std::vector<std::pair<std::string,std::string>> params;
        NodePtr node;
        int slot;
    };
    struct ClassInfo {
        std::string name, parent;
        std::vector<std::pair<std::string,std::string>> fields; // (type, name), own only
        std::vector<MethodSig> methods;                          // own only
        int ownFieldOffset;                                      // after parent fields
        int totalSize;
    };
    std::map<std::string, ClassInfo> classes_;
    std::map<std::string,std::string> varClass_;
    std::vector<std::string> code_;
    int tempCounter_ = 0;
    int labelCounter_ = 0;
    std::string newTemp();
    std::string newLabel();
    void collectClasses(const NodePtr& ast);
    int parentSize(const std::string& cls);
    int fieldOffset(const std::string& cls, const std::string& field);
    int typeSize(const std::string& dt);
    std::string mangle(const MethodSig& m);
    std::string paramsText(const std::vector<std::pair<std::string,std::string>>& ps);
    std::string argsText(const std::vector<std::shared_ptr<Node>>& args, std::vector<std::string>& places);
    std::string expr(const NodePtr& n);
    void stmt(const NodePtr& n);
    void block(const NodePtr& n);
    void emitClass(const ClassInfo& c);
    void emitMethod(const std::string& cls, const MethodSig& m);
};
