#pragma once
#include <string>
#include <vector>
#include <map>
#include <memory>
#include "token.h"

enum class DataType { INTEGER, FLOAT, STRING, ARRAY, STACK, UNKNOWN };
enum class SymbolKind { VARIABLE, FUNCTION, METHOD, CLASS, PARAMETER };

struct Symbol {
    std::string name;
    DataType dataType = DataType::UNKNOWN;
    SymbolKind kind = SymbolKind::VARIABLE;
    std::string scope = "global";
    // Typed storage values (only the field matching dataType is meaningful)
    long long intValue = 0;
    double floatValue = 0.0;
    std::string stringValue;
    std::vector<std::string> arrayValues;
    std::vector<std::string> stackValues;
    bool initialized = false;
    std::vector<std::string> paramTypes; // function/method signature
    bool hasParent = false;
    std::string parentClass;
    int line = 0;
    int column = 0;
    int sizeBytes = 0;   // computed on add
    int offset = -1;     // offset within scope frame
};

class SymbolTable {
public:
    SymbolTable();
    bool add(const Symbol& sym);
    bool update(const std::string& name, const Symbol& patch);
    bool update(const std::string& name, const std::string& newValue);
    Symbol* search(const std::string& name);
    Symbol* searchInScope(const std::string& name, const std::string& scope);
    std::vector<Symbol> retrieve();
    std::vector<Symbol> retrieveInScope(const std::string& scope);
    bool remove(const std::string& name, const std::string& scope);
    void enterScope(const std::string& scope);
    void exitScope();
    std::string currentScope() const;
    int size() const;
    std::string display() const;
private:
    std::map<std::string, std::map<std::string, Symbol>> scopes_;
    std::vector<std::string> scopeStack_;
};

DataType dataTypeFromString(const std::string& s);
std::string dataTypeToString(DataType t);
std::string symbolKindToString(SymbolKind k);
