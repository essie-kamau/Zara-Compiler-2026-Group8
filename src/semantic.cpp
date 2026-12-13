#include "semantic.h"
#include <set>
#include <algorithm>

void SemanticAnalyzer::error(const std::string& m){ errors_.push_back(m); }

std::vector<std::string> SemanticAnalyzer::analyze(const NodePtr& ast){
    errors_.clear();
    classParent_.clear(); classFields_.clear(); classMethods_.clear(); varClass_.clear();
    visit(ast);
    return errors_;
}
std::string SemanticAnalyzer::classOfExpr(const NodePtr& n){
    if(!n) return "";
    if(n->kind==Node::NEWOBJ) return n->name;
    if(n->kind==Node::IDENT){
        std::map<std::string,std::string>::iterator it=varClass_.find(n->name);
        if(it!=varClass_.end()) return it->second;
    }
    return "";
}
bool SemanticAnalyzer::lookupField(const std::string& cls, const std::string& name, DataType& out){
    std::string cur=cls;
    while(!cur.empty()){
        std::map<std::string, std::map<std::string, DataType> >::iterator ci=classFields_.find(cur);
        if(ci!=classFields_.end()){
            std::map<std::string, DataType>::iterator fi=ci->second.find(name);
            if(fi!=ci->second.end()){ out=fi->second; return true; }
        }
        std::map<std::string,std::string>::iterator pi=classParent_.find(cur);
        cur=(pi==classParent_.end())? "" : pi->second;
    }
    return false;
}
bool SemanticAnalyzer::lookupMethods(const std::string& cls, const std::string& name, std::vector<MethodInfo>& out){
    std::string cur=cls;
    while(!cur.empty()){
        std::map<std::string, std::map<std::string, std::vector<MethodInfo> > >::iterator ci=classMethods_.find(cur);
        if(ci!=classMethods_.end()){
            std::map<std::string, std::vector<MethodInfo> >::iterator mi=ci->second.find(name);
            if(mi!=ci->second.end()){ out=mi->second; return true; }
        }
        std::map<std::string,std::string>::iterator pi=classParent_.find(cur);
        cur=(pi==classParent_.end())? "" : pi->second;
    }
    return false;
}

void SemanticAnalyzer::visit(const NodePtr& n){
    if(!n) return;
    switch(n->kind){
        case Node::PROGRAM: visitProgram(n); break;
        case Node::VARDECL: visitVarDecl(n); break;
        case Node::ASSIGN: visitAssign(n); break;
        case Node::IF: visitIf(n); break;
        case Node::FOR: visitFor(n); break;
        case Node::DOWHILE: visitDoWhile(n); break;
        case Node::WHILE: visitWhile(n); break;
        case Node::RETURN: visitReturn(n); break;
        case Node::PRINT: visitPrint(n); break;
        case Node::BLOCK: visitBlock(n); break;
        case Node::FUNCTION: visitFunction(n); break;
        case Node::CLASSDECL: visitClass(n); break;
        default: break;
    }
}

void SemanticAnalyzer::visitProgram(const NodePtr& n){ for(auto& s: n->statements) visit(s); }
void SemanticAnalyzer::visitVarDecl(const NodePtr& n){
    DataType dt=dataTypeFromString(n->dataType);
    if(st_.searchInScope(n->name, st_.currentScope())) error("Duplicate variable declaration: "+n->name);
    Symbol sym; sym.name=n->name; sym.dataType=dt; sym.kind=SymbolKind::VARIABLE; sym.scope=st_.currentScope();
    sym.initialized = (n->init!=nullptr);
    st_.add(sym);
    if(n->init && n->init->kind==Node::NEWOBJ){
        varClass_[n->name]=n->init->name;
        DataType it;
        exprType(n->init, it);
        return;
    }
    Symbol* dcls=st_.search(n->dataType);
    if(dcls && dcls->kind==SymbolKind::CLASS) varClass_[n->name]=n->dataType;
    if(n->init){
        DataType it;
        if(exprType(n->init, it) && it!=dt) error("Type mismatch in declaration of "+n->name+": "+dataTypeToString(dt)+" vs "+dataTypeToString(it));
        // Array/Stack literals: parser gives single expr; record element init via literal node name
        Symbol* s=st_.search(n->name);
        if(s && dt==DataType::ARRAY){
            if(n->init->kind==Node::LITERAL) s->arrayValues.push_back(n->init->name);
        }
        if(s && dt==DataType::STACK){
            if(n->init->kind==Node::LITERAL) s->stackValues.push_back(n->init->name);
        }
    }
}
void SemanticAnalyzer::visitAssign(const NodePtr& n){
    Symbol* sym=st_.search(n->name);
    if(!sym){ error("Undeclared variable: "+n->name); return; }
    if(n->expr && n->expr->kind==Node::NEWOBJ){
        varClass_[n->name]=n->expr->name;
        DataType it; exprType(n->expr, it);
        sym->initialized=true;
        return;
    }
    DataType rhs;
    if(exprType(n->expr, rhs) && rhs!=sym->dataType) error("Type mismatch in assignment to "+n->name+": "+dataTypeToString(sym->dataType)+" vs "+dataTypeToString(rhs));
    sym->initialized=true;
}
void SemanticAnalyzer::visitIf(const NodePtr& n){
    DataType ct;
    if(exprType(n->cond, ct) && ct!=DataType::INTEGER && ct!=DataType::FLOAT) error("Condition must be Boolean-like (Integer/Float)");
    visit(n->thenBranch);
    if(n->elseBranch) visit(n->elseBranch);
}
void SemanticAnalyzer::visitFor(const NodePtr& n){
    if(n->init) visit(n->init);
    if(n->cond){ DataType ct; if(exprType(n->cond, ct) && ct!=DataType::INTEGER && ct!=DataType::FLOAT) error("For condition must be Integer/Float"); }
    if(n->incr) visit(n->incr);
    visit(n->body);
}
void SemanticAnalyzer::visitDoWhile(const NodePtr& n){
    visit(n->body);
    DataType ct;
    if(exprType(n->cond, ct) && ct!=DataType::INTEGER && ct!=DataType::FLOAT) error("Do-while condition must be Integer/Float");
}
void SemanticAnalyzer::visitWhile(const NodePtr& n){
    DataType ct;
    if(exprType(n->cond, ct) && ct!=DataType::INTEGER && ct!=DataType::FLOAT) error("While condition must be Integer/Float");
    visit(n->body);
}
void SemanticAnalyzer::visitReturn(const NodePtr& n){
    DataType rt;
    bool hasRt = n->expr && exprType(n->expr, rt);
    if(hasCurrentReturn_ && hasRt && rt!=currentReturn_) error("Return type mismatch: expected "+dataTypeToString(currentReturn_)+", got "+dataTypeToString(rt));
}
void SemanticAnalyzer::visitPrint(const NodePtr& n){ DataType t; exprType(n->expr, t); }
void SemanticAnalyzer::visitBlock(const NodePtr& n){ for(auto& s: n->statements) visit(s); }
void SemanticAnalyzer::visitFunction(const NodePtr& n){
    bool hasDt = n->retType!="void";
    DataType dt = hasDt? dataTypeFromString(n->retType) : DataType::STRING;
    Symbol sym; sym.name=n->name; sym.dataType=hasDt?dt:DataType::STRING;
    sym.kind=(currentClass_.empty()? SymbolKind::FUNCTION : SymbolKind::METHOD);
    sym.scope=st_.currentScope();
    for(auto& p: n->params) sym.paramTypes.push_back(p.first);
    sym.initialized=true;
    st_.add(sym);
    st_.enterScope(n->name);
    for(auto& p: n->params){
        Symbol ps; ps.name=p.second; ps.dataType=dataTypeFromString(p.first); ps.kind=SymbolKind::PARAMETER; ps.scope=n->name; ps.initialized=true;
        st_.add(ps);
    }
    bool prevHas=hasCurrentReturn_; DataType prev=currentReturn_;
    hasCurrentReturn_=hasDt; currentReturn_=dt;
    visit(n->body);
    hasCurrentReturn_=prevHas; currentReturn_=prev;
    st_.exitScope();
}
void SemanticAnalyzer::visitClass(const NodePtr& n){
    if(n->hasParentClass){
        Symbol* par=st_.search(n->parentClass);
        if(!par || par->kind!=SymbolKind::CLASS) error("Inheritance from undeclared class: "+n->parentClass);
    }
    Symbol sym; sym.name=n->name; sym.dataType=DataType::STRING; sym.kind=SymbolKind::CLASS; sym.scope=st_.currentScope();
    sym.hasParent = n->hasParentClass; sym.parentClass = n->parentClass;
    classParent_[n->name]=n->hasParentClass? n->parentClass : "";
    if(n->body) for(size_t i=0;i<n->body->statements.size();i++){
        NodePtr m=n->body->statements[i];
        if(m->kind==Node::VARDECL) classFields_[n->name][m->name]=dataTypeFromString(m->dataType);
        else if(m->kind==Node::FUNCTION){
            MethodInfo mi;
            for(size_t k=0;k<m->params.size();k++) mi.params.push_back(dataTypeFromString(m->params[k].first));
            mi.ret = (m->retType=="void")? DataType::STRING : dataTypeFromString(m->retType);
            classMethods_[n->name][m->name].push_back(mi);
        }
    }
    st_.add(sym);
    st_.enterScope(n->name);
    std::string prev=currentClass_; currentClass_=n->name;
    visit(n->body);
    currentClass_=prev;
    st_.exitScope();
}

bool SemanticAnalyzer::exprType(const NodePtr& n, DataType& out){
    if(!n) return false;
    if(n->kind==Node::LITERAL){
        if(n->literalType=="Integer"){ out=DataType::INTEGER; return true; }
        if(n->literalType=="Float"){ out=DataType::FLOAT; return true; }
        if(n->literalType=="String"){ out=DataType::STRING; return true; }
        return false;
    }
    if(n->kind==Node::IDENT){
        Symbol* s=st_.search(n->name);
        if(!s){ error("Undeclared identifier: "+n->name); return false; }
        if(!s->initialized && s->kind==SymbolKind::VARIABLE) error("Use of possibly uninitialized variable: "+n->name);
        out=s->dataType; return true;
    }
    if(n->kind==Node::INDEX){
        // base must be Array or Stack; index must be Integer
        DataType bt;
        bool ok=exprType(n->left, bt);
        DataType it;
        bool iok=exprType(n->indexExpr, it);
        if(ok && bt!=DataType::ARRAY && bt!=DataType::STACK) error("Indexing requires Array or Stack, got "+dataTypeToString(bt));
        if(iok && it!=DataType::INTEGER) error("Array/Stack index must be Integer, got "+dataTypeToString(it));
        out=DataType::STRING; return ok && iok;
    }
    if(n->kind==Node::MEMBER){
        std::string cls=classOfExpr(n->left);
        if(!cls.empty()){
            DataType ft;
            if(lookupField(cls, n->name, ft)){ out=ft; return true; }
            error("Class "+cls+" has no member '"+n->name+"'");
            return false;
        }
        DataType ot;
        if(!exprType(n->left, ot)) return false;
        Symbol* m=st_.search(n->name);
        if(!m){ error("No member '"+n->name+"' found"); return false; }
        out=m->dataType; return true;
    }
    if(n->kind==Node::CALL){
        if(n->left && n->left->kind==Node::MEMBER){
            std::string cls=classOfExpr(n->left->left);
            if(!cls.empty()){
                std::vector<MethodInfo> overloads;
                std::vector<DataType> argTypes;
                for(size_t k=0;k<n->args.size();k++){ DataType at=DataType::UNKNOWN; exprType(n->args[k], at); argTypes.push_back(at); }
                if(!lookupMethods(cls, n->name, overloads)){ error("Class "+cls+" has no method '"+n->name+"'"); return false; }
                bool arityOk=false;
                for(size_t k=0;k<overloads.size();k++){
                    const MethodInfo& mi=overloads[k];
                    if(mi.params.size()!=argTypes.size()) continue;
                    arityOk=true;
                    bool typesOk=true;
                    for(size_t j=0;j<argTypes.size();j++) if(mi.params[j]!=DataType::UNKNOWN && argTypes[j]!=mi.params[j]) typesOk=false;
                    if(typesOk){ out=mi.ret; return true; }
                }
                if(!arityOk) error("Arity mismatch in call to "+cls+"::"+n->name+": expected "+std::to_string(overloads[0].params.size())+", got "+std::to_string(argTypes.size()));
                else error("Argument type mismatch in call to "+cls+"::"+n->name);
                out=overloads[0].ret;
                return true;
            }
        }
        Symbol* callee=st_.search(n->name);
        if(!callee && n->left){
            // member call: left may be MEMBER node
            callee=st_.search(n->name);
        }
        if(!callee){ error("Call to undeclared function/method: "+n->name); for(auto& a: n->args){ DataType t; exprType(a,t);} return false; }
        if(callee->paramTypes.size()!=n->args.size()) error("Arity mismatch in call to "+n->name+": expected "+std::to_string(callee->paramTypes.size())+", got "+std::to_string(n->args.size()));
        size_t lim=std::min(callee->paramTypes.size(), n->args.size());
        for(size_t k=0;k<lim;k++){ DataType at; if(exprType(n->args[k], at)){ DataType exp=dataTypeFromString(callee->paramTypes[k]); if(exp!=DataType::UNKNOWN && at!=exp) error("Argument type mismatch in call to "+n->name); } }
        out=callee->dataType; return true;
    }
    if(n->kind==Node::NEWOBJ){
        Symbol* cls=st_.search(n->name);
        if(!cls || cls->kind!=SymbolKind::CLASS) error("Instantiation of undeclared class: "+n->name);
        for(auto& a: n->args){ DataType t; exprType(a,t); }
        out=DataType::STRING; return cls!=nullptr;
    }
    if(n->kind==Node::UNARYOP) return exprType(n->operand, out);
    if(n->kind==Node::BINOP){
        DataType lt, rt;
        bool hl=exprType(n->left, lt);
        bool hr=exprType(n->right, rt);
        std::set<DataType> nums{DataType::INTEGER,DataType::FLOAT};
        if(n->op=="+"||n->op=="-"||n->op=="*"||n->op=="/"){
            if(hl && hr && nums.count(lt) && nums.count(rt)){
                out = (lt==DataType::FLOAT || rt==DataType::FLOAT)? DataType::FLOAT : DataType::INTEGER;
                return true;
            }
            error("Arithmetic operands must be numeric");
            return false;
        }
        if(n->op==">"||n->op=="<"||n->op==">="||n->op=="<="){
            if(hl && hr && nums.count(lt) && nums.count(rt)){ out=DataType::INTEGER; return true; }
            error("Comparison operands must be numeric");
            return false;
        }
        if(n->op=="=="||n->op=="!="){ out=DataType::INTEGER; return true; }
        return false;
    }
    return false;
}
