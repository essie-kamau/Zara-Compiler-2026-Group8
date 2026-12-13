#include "symbol_table.h"
#include <sstream>

DataType dataTypeFromString(const std::string& s) {
    if (s=="Integer") return DataType::INTEGER;
    if (s=="Float") return DataType::FLOAT;
    if (s=="String") return DataType::STRING;
    if (s=="Array") return DataType::ARRAY;
    if (s=="Stack") return DataType::STACK;
    return DataType::UNKNOWN;
}
std::string dataTypeToString(DataType t) {
    switch(t){case DataType::INTEGER:return "Integer";case DataType::FLOAT:return "Float";case DataType::STRING:return "String";case DataType::ARRAY:return "Array";case DataType::STACK:return "Stack";default:return "Unknown";}
}
std::string symbolKindToString(SymbolKind k) {
    switch(k){case SymbolKind::VARIABLE:return "variable";case SymbolKind::FUNCTION:return "function";case SymbolKind::METHOD:return "method";case SymbolKind::CLASS:return "class";case SymbolKind::PARAMETER:return "parameter";}
    return "unknown";
}

SymbolTable::SymbolTable() { scopes_["global"]; scopeStack_ = {"global"}; }

bool SymbolTable::add(const Symbol& sym) {
    auto scope = sym.scope.empty()? currentScope() : sym.scope;
    if (!scopes_.count(scope)) scopes_[scope]={};
    if (scopes_[scope].count(sym.name)) return false;
    Symbol copy = sym; copy.scope = scope;
    // compute size and frame offset (shadowing allowed across scopes, rejected within same scope)
    int sz = 0;
    switch(copy.dataType){
        case DataType::INTEGER: sz=4; break;
        case DataType::FLOAT: sz=8; break;
        case DataType::STRING: sz=16; break;
        case DataType::ARRAY: sz=8 + 8*(int)copy.arrayValues.size(); break;
        case DataType::STACK: sz=8 + 8*(int)copy.stackValues.size(); break;
        default: sz=0; break;
    }
    copy.sizeBytes = sz;
    int off = 0;
    for (auto& kv : scopes_[scope]) off += kv.second.sizeBytes;
    copy.offset = off;
    scopes_[scope][sym.name]=copy;
    return true;
}
bool SymbolTable::update(const std::string& name, const Symbol& patch) {
    Symbol* s = search(name);
    if (!s) return false;
    if (patch.dataType!=DataType::UNKNOWN) s->dataType = patch.dataType;
    if (patch.kind!=SymbolKind::VARIABLE || patch.name.empty()) { /* keep unless explicitly set via non-default */ }
    s->kind = patch.kind;
    s->intValue = patch.intValue;
    s->floatValue = patch.floatValue;
    s->stringValue = patch.stringValue;
    s->arrayValues = patch.arrayValues;
    s->stackValues = patch.stackValues;
    s->initialized = patch.initialized;
    if (!patch.paramTypes.empty()) s->paramTypes = patch.paramTypes;
    if (patch.hasParent) { s->hasParent=true; s->parentClass=patch.parentClass; }
    return true;
}
bool SymbolTable::update(const std::string& name, const std::string& newValue) {
    Symbol* s = search(name);
    if (!s) return false;
    s->stringValue = newValue;
    s->initialized = true;
    return true;
}
Symbol* SymbolTable::search(const std::string& name) {
    for (int i=(int)scopeStack_.size()-1;i>=0;--i){
        auto sc = scopeStack_[i];
        auto it = scopes_.find(sc);
        if (it!=scopes_.end()){
            auto f = it->second.find(name);
            if (f!=it->second.end()) return &f->second;
        }
    }
    auto g = scopes_.find("global");
    if (g!=scopes_.end()){
        auto f=g->second.find(name);
        if(f!=g->second.end()) return &f->second;
    }
    return nullptr;
}
Symbol* SymbolTable::searchInScope(const std::string& name, const std::string& scope){
    auto it=scopes_.find(scope); if(it==scopes_.end()) return nullptr;
    auto f=it->second.find(name); return f==it->second.end()? nullptr : &f->second;
}
std::vector<Symbol> SymbolTable::retrieve(){ std::vector<Symbol> out; for(auto& kv: scopes_) for(auto& kv2: kv.second) out.push_back(kv2.second); return out; }
std::vector<Symbol> SymbolTable::retrieveInScope(const std::string& scope){ std::vector<Symbol> out; auto it=scopes_.find(scope); if(it!=scopes_.end()) for(auto& kv: it->second) out.push_back(kv.second); return out; }
bool SymbolTable::remove(const std::string& name, const std::string& scope){ auto it=scopes_.find(scope); if(it==scopes_.end()) return false; return it->second.erase(name)>0; }
void SymbolTable::enterScope(const std::string& scope){ if(!scopes_.count(scope)) scopes_[scope]={}; scopeStack_.push_back(scope); }
void SymbolTable::exitScope(){ if(scopeStack_.size()>1) scopeStack_.pop_back(); }
std::string SymbolTable::currentScope() const { return scopeStack_.back(); }
int SymbolTable::size() const { int n=0; for(auto& kv: scopes_) n+=(int)kv.second.size(); return n; }
std::string SymbolTable::display() const {
    std::ostringstream oss;
    for(auto& kv: scopes_){
        oss<<"Scope: "<<kv.first<<"\n";
        for(auto& kv2: kv.second){
            oss<<"  Symbol(name='"<<kv2.second.name<<"', type="<<dataTypeToString(kv2.second.dataType)<<", kind="<<symbolKindToString(kv2.second.kind)<<", scope='"<<kv2.second.scope<<"')\n";
        }
    }
    return oss.str();
}
