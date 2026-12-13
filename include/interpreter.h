#pragma once
#include <string>
#include <vector>
#include <map>
#include <memory>
#include "parser.h"

// Post-Week-11 enhancement: tree-walking interpreter.
// Executes a semantically valid Zara AST directly: global/local
// scopes, functions and methods (with `this`), class instances with
// inherited fields, loops/conditionals, arrays/stacks by value.
// Print output is returned by run(); runtime failures (e.g.
// division by zero, index out of range) land in errors() instead of
// crashing, so the integrated compiler can offer `--run`.
class Interpreter {
public:
    std::vector<std::string> run(const NodePtr& ast);
    const std::vector<std::string>& errors() const { return errors_; }
private:
    struct Object;
    struct Value {
        enum Type { INT, FLOAT, STRING, OBJECT, ARRAY, STACK, VOID } type;
        long long i;
        double f;
        std::string s;
        std::shared_ptr<Object> obj;
        std::vector<Value> elems;
        Value() : type(VOID), i(0), f(0) {}
        static Value makeInt(long long v){ Value x; x.type=INT; x.i=v; return x; }
        static Value makeFloat(double v){ Value x; x.type=FLOAT; x.f=v; return x; }
        static Value makeString(const std::string& v){ Value x; x.type=STRING; x.s=v; return x; }
        static Value makeVoid(){ return Value(); }
    };
    struct Object {
        std::string className;
        std::map<std::string, Value> fields;
    };
    struct ReturnSignal { Value value; };
    struct RuntimeFailure { std::string message; };

    std::vector<std::map<std::string, Value> > scopes_;
    std::map<std::string, NodePtr> functions_;
    std::map<std::string, NodePtr> classes_;
    std::vector<std::string> outputs_;
    std::vector<std::string> errors_;
    int callDepth_;

    Value* lookupLocal(const std::string& name);
    Value* lookupGlobal(const std::string& name);
    void declare(const std::string& name, const Value& v);
    void assignVar(const std::string& name, const Value& v);
    bool truthy(const Value& v);
    bool valuesEqual(const Value& a, const Value& b);
    std::string format(const Value& v);
    double asFloat(const Value& v);
    long long asInt(const Value& v);
    std::string stripQuotes(const std::string& s);
    Value defaultValue(const std::string& dataType);
    std::shared_ptr<Object> makeObject(const std::string& cls, int depth);
    void collectFields(const std::string& cls, std::vector<std::pair<std::string,std::string> >& out, int depth);
    std::string typeTagOf(const Value& v);
    NodePtr findMethod(const std::string& cls, const std::string& name, const std::vector<Value>& args, int depth);
    Value callFunction(const NodePtr& fn, const std::vector<Value>& args, const Value& thisObj, bool hasThis);
    Value eval(const NodePtr& n);
    void exec(const NodePtr& n);
    void execBlock(const NodePtr& n);
    void execStatements(const std::vector<NodePtr>& stmts);
};
