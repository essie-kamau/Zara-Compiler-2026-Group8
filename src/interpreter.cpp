#include "interpreter.h"
#include <sstream>
#include <cstdlib>

// Local frames only (everything above the global frame at index 0), so
// `this` fields can be consulted before globals, matching semantic order.
Interpreter::Value* Interpreter::lookupLocal(const std::string& name){
    for(int i=(int)scopes_.size()-1;i>=1;i--){
        std::map<std::string,Value>::iterator it=scopes_[i].find(name);
        if(it!=scopes_[i].end()) return &it->second;
    }
    return NULL;
}
Interpreter::Value* Interpreter::lookupGlobal(const std::string& name){
    if(scopes_.empty()) return NULL;
    std::map<std::string,Value>::iterator it=scopes_[0].find(name);
    return it==scopes_[0].end()? NULL : &it->second;
}
void Interpreter::declare(const std::string& name, const Value& v){ scopes_.back()[name]=v; }
void Interpreter::assignVar(const std::string& name, const Value& v){
    Value* p=lookupLocal(name);
    if(p){ *p=v; return; }
    Value* th=lookupLocal("this");
    if(th && th->type==Value::OBJECT && th->obj->fields.count(name)){ th->obj->fields[name]=v; return; }
    p=lookupGlobal(name);
    if(p){ *p=v; return; }
    declare(name, v);
}
bool Interpreter::truthy(const Value& v){
    switch(v.type){
        case Value::INT: return v.i!=0;
        case Value::FLOAT: return v.f!=0;
        case Value::STRING: return !v.s.empty();
        case Value::OBJECT: return true;
        default: return false;
    }
}
std::string Interpreter::format(const Value& v){
    switch(v.type){
        case Value::INT: return std::to_string(v.i);
        case Value::FLOAT: { std::ostringstream o; o<<v.f; return o.str(); }
        case Value::STRING: return v.s;
        case Value::OBJECT: return "<"+v.obj->className+" object>";
        case Value::ARRAY: case Value::STACK: {
            std::string s="[";
            for(size_t i=0;i<v.elems.size();i++){ if(i) s+=", "; s+=format(v.elems[i]); }
            return s+"]";
        }
        default: return "";
    }
}
double Interpreter::asFloat(const Value& v){
    if(v.type==Value::FLOAT) return v.f;
    if(v.type==Value::INT) return (double)v.i;
    return 0;
}
long long Interpreter::asInt(const Value& v){
    if(v.type==Value::INT) return v.i;
    if(v.type==Value::FLOAT) return (long long)v.f;
    return 0;
}
bool Interpreter::valuesEqual(const Value& a, const Value& b){
    bool anum=(a.type==Value::INT || a.type==Value::FLOAT);
    bool bnum=(b.type==Value::INT || b.type==Value::FLOAT);
    if(anum && bnum){
        if(a.type==Value::INT && b.type==Value::INT) return a.i==b.i;
        return asFloat(a)==asFloat(b);
    }
    if(a.type!=b.type) return false;
    if(a.type==Value::STRING) return a.s==b.s;
    if(a.type==Value::OBJECT) return a.obj==b.obj;
    if(a.type==Value::ARRAY || a.type==Value::STACK){
        if(a.elems.size()!=b.elems.size()) return false;
        for(size_t i=0;i<a.elems.size();i++) if(!valuesEqual(a.elems[i], b.elems[i])) return false;
        return true;
    }
    return true;
}
std::string Interpreter::stripQuotes(const std::string& s){
    if(s.size()>=2 && (s[0]=='"' || s[0]=='\'') && s[s.size()-1]==s[0]) return s.substr(1, s.size()-2);
    return s;
}
Interpreter::Value Interpreter::defaultValue(const std::string& dataType){
    if(dataType=="Integer") return Value::makeInt(0);
    if(dataType=="Float") return Value::makeFloat(0);
    if(dataType=="String") return Value::makeString("");
    if(dataType=="Array"){ Value v; v.type=Value::ARRAY; return v; }
    if(dataType=="Stack"){ Value v; v.type=Value::STACK; return v; }
    if(classes_.count(dataType)){ Value v; v.type=Value::OBJECT; v.obj=makeObject(dataType, 0); return v; }
    return Value::makeInt(0);
}
void Interpreter::collectFields(const std::string& cls, std::vector<std::pair<std::string,std::string> >& out, int depth){
    if(depth>32) return;
    std::map<std::string,NodePtr>::iterator it=classes_.find(cls);
    if(it==classes_.end()) return;
    NodePtr n=it->second;
    if(n->hasParentClass) collectFields(n->parentClass, out, depth+1);
    if(n->body) for(size_t i=0;i<n->body->statements.size();i++){
        NodePtr m=n->body->statements[i];
        if(m->kind==Node::VARDECL) out.push_back(std::make_pair(m->dataType, m->name));
    }
}
std::shared_ptr<Interpreter::Object> Interpreter::makeObject(const std::string& cls, int depth){
    std::shared_ptr<Object> obj=std::make_shared<Object>();
    obj->className=cls;
    if(depth>32) return obj;
    std::vector<std::pair<std::string,std::string> > fields;
    collectFields(cls, fields, 0);
    for(size_t i=0;i<fields.size();i++){
        if(classes_.count(fields[i].first)){
            Value o; o.type=Value::OBJECT; o.obj=makeObject(fields[i].first, depth+1);
            obj->fields[fields[i].second]=o;
        } else obj->fields[fields[i].second]=defaultValue(fields[i].first);
    }
    return obj;
}
std::string Interpreter::typeTagOf(const Value& v){
    switch(v.type){
        case Value::INT: return "Integer";
        case Value::FLOAT: return "Float";
        case Value::STRING: return "String";
        case Value::ARRAY: return "Array";
        case Value::STACK: return "Stack";
        case Value::OBJECT: return v.obj? v.obj->className : "";
        default: return "";
    }
}
NodePtr Interpreter::findMethod(const std::string& cls, const std::string& name, const std::vector<Value>& args, int depth){
    if(depth>32) return NULL;
    std::map<std::string,NodePtr>::iterator it=classes_.find(cls);
    if(it==classes_.end()) return NULL;
    NodePtr n=it->second;
    NodePtr firstMatch=NULL, arityMatch=NULL;
    if(n->body) for(size_t i=0;i<n->body->statements.size();i++){
        NodePtr m=n->body->statements[i];
        if(m->kind!=Node::FUNCTION || m->name!=name) continue;
        if(!firstMatch) firstMatch=m;
        if(m->params.size()!=args.size()) continue;
        bool typesOk=true;
        for(size_t k=0;k<args.size();k++)
            if(typeTagOf(args[k])!=m->params[k].first) typesOk=false;
        if(typesOk) return m;
        if(!arityMatch) arityMatch=m;
    }
    if(firstMatch) return arityMatch? arityMatch : firstMatch;
    if(n->hasParentClass) return findMethod(n->parentClass, name, args, depth+1);
    return NULL;
}
Interpreter::Value Interpreter::callFunction(const NodePtr& fn, const std::vector<Value>& args, const Value& thisObj, bool hasThis){
    const int kMaxCallDepth=1000;
    if(callDepth_>=kMaxCallDepth) throw RuntimeFailure{"Maximum call depth exceeded"};
    callDepth_++;
    std::vector<std::map<std::string,Value> > callerScopes;
    if(scopes_.size()>1) callerScopes.assign(scopes_.begin()+1, scopes_.end());
    scopes_.resize(1);
    scopes_.push_back(std::map<std::string,Value>());
    for(size_t k=0;k<fn->params.size();k++)
        declare(fn->params[k].second, k<args.size()? args[k] : defaultValue(fn->params[k].first));
    if(hasThis) declare("this", thisObj);
    Value result=Value::makeVoid();
    try { execBlock(fn->body); }
    catch(ReturnSignal& r){ result=r.value; }
    catch(...){
        callDepth_--;
        scopes_.resize(1);
        for(size_t i=0;i<callerScopes.size();i++) scopes_.push_back(callerScopes[i]);
        throw;
    }
    callDepth_--;
    scopes_.resize(1);
    for(size_t i=0;i<callerScopes.size();i++) scopes_.push_back(callerScopes[i]);
    return result;
}

Interpreter::Value Interpreter::eval(const NodePtr& n){
    if(!n) return Value::makeVoid();
    switch(n->kind){
        case Node::LITERAL: {
            if(n->literalType=="Integer") return Value::makeInt(std::strtoll(n->name.c_str(), NULL, 10));
            if(n->literalType=="Float") return Value::makeFloat(std::strtod(n->name.c_str(), NULL));
            return Value::makeString(stripQuotes(n->name));
        }
        case Node::IDENT: {
            Value* p=lookupLocal(n->name);
            if(p) return *p;
            Value* th=lookupLocal("this");
            if(th && th->type==Value::OBJECT){
                std::map<std::string,Value>::iterator it=th->obj->fields.find(n->name);
                if(it!=th->obj->fields.end()) return it->second;
            }
            p=lookupGlobal(n->name);
            if(p) return *p;
            throw RuntimeFailure{"Undeclared variable: "+n->name};
        }
        case Node::UNARYOP: {
            Value v=eval(n->operand);
            if(n->op=="-"){
                if(v.type==Value::FLOAT) return Value::makeFloat(-v.f);
                return Value::makeInt(-asInt(v));
            }
            return v;
        }
        case Node::BINOP: {
            Value l=eval(n->left), r=eval(n->right);
            if(n->op=="==" || n->op=="!="){
                bool eq=valuesEqual(l, r);
                return Value::makeInt((n->op=="=="? eq : !eq)? 1 : 0);
            }
            if(n->op==">" || n->op=="<" || n->op==">=" || n->op=="<="){
                bool res;
                if(l.type==Value::FLOAT || r.type==Value::FLOAT){
                    double a=asFloat(l), b=asFloat(r);
                    res = n->op==">"? a>b : n->op=="<"? a<b : n->op==">="? a>=b : a<=b;
                } else {
                    long long a=asInt(l), b=asInt(r);
                    res = n->op==">"? a>b : n->op=="<"? a<b : n->op==">="? a>=b : a<=b;
                }
                return Value::makeInt(res? 1 : 0);
            }
            if((l.type==Value::STRING || r.type==Value::STRING) && n->op=="+")
                return Value::makeString(format(l)+format(r));
            if(l.type==Value::STRING || r.type==Value::STRING)
                throw RuntimeFailure{"Arithmetic on String operand"};
            if(l.type==Value::FLOAT || r.type==Value::FLOAT){
                double a=asFloat(l), b=asFloat(r);
                if(n->op=="+") return Value::makeFloat(a+b);
                if(n->op=="-") return Value::makeFloat(a-b);
                if(n->op=="*") return Value::makeFloat(a*b);
                if(n->op=="/"){ if(b==0) throw RuntimeFailure{"Division by zero"}; return Value::makeFloat(a/b); }
            } else {
                long long a=asInt(l), b=asInt(r);
                if(n->op=="+") return Value::makeInt(a+b);
                if(n->op=="-") return Value::makeInt(a-b);
                if(n->op=="*") return Value::makeInt(a*b);
                if(n->op=="/"){ if(b==0) throw RuntimeFailure{"Division by zero"}; return Value::makeInt(a/b); }
            }
            throw RuntimeFailure{"Unsupported operator: "+n->op};
        }
        case Node::CALL: {
            std::vector<Value> argVals;
            for(size_t i=0;i<n->args.size();i++) argVals.push_back(eval(n->args[i]));
            if(n->left && n->left->kind==Node::MEMBER){
                Value obj=eval(n->left->left);
                if(obj.type!=Value::OBJECT || !obj.obj) throw RuntimeFailure{"Method call on non-object"};
                NodePtr fn=findMethod(obj.obj->className, n->name, argVals, 0);
                if(!fn) throw RuntimeFailure{"No method '"+n->name+"' in class "+obj.obj->className};
                return callFunction(fn, argVals, obj, true);
            }
            std::map<std::string,NodePtr>::iterator it=functions_.find(n->name);
            if(it!=functions_.end()) return callFunction(it->second, argVals, Value::makeVoid(), false);
            Value* th=lookupLocal("this");
            if(th && th->type==Value::OBJECT && th->obj){
                NodePtr fn=findMethod(th->obj->className, n->name, argVals, 0);
                if(fn) return callFunction(fn, argVals, *th, true);
            }
            throw RuntimeFailure{"Call to undefined function: "+n->name};
        }
        case Node::MEMBER: {
            Value base=eval(n->left);
            if(base.type!=Value::OBJECT || !base.obj) throw RuntimeFailure{"Member access on non-object"};
            std::map<std::string,Value>::iterator it=base.obj->fields.find(n->name);
            if(it==base.obj->fields.end()) throw RuntimeFailure{"No field '"+n->name+"' in class "+base.obj->className};
            return it->second;
        }
        case Node::INDEX: {
            Value base=eval(n->left);
            long long idx=asInt(eval(n->indexExpr));
            if(base.type!=Value::ARRAY && base.type!=Value::STACK) throw RuntimeFailure{"Indexing non-array value"};
            if(idx<0 || idx>=(long long)base.elems.size()) throw RuntimeFailure{"Index out of range: "+std::to_string(idx)+" (size "+std::to_string(base.elems.size())+")"};
            return base.elems[(size_t)idx];
        }
        case Node::NEWOBJ: {
            for(size_t i=0;i<n->args.size();i++) (void)eval(n->args[i]);
            if(!classes_.count(n->name)) throw RuntimeFailure{"Instantiation of undeclared class: "+n->name};
            Value v; v.type=Value::OBJECT; v.obj=makeObject(n->name, 0); return v;
        }
        default: return Value::makeVoid();
    }
}

void Interpreter::exec(const NodePtr& n){
    if(!n) return;
    switch(n->kind){
        case Node::VARDECL: {
            Value v=n->init? eval(n->init) : defaultValue(n->dataType);
            declare(n->name, v);
            break;
        }
        case Node::ASSIGN: assignVar(n->name, eval(n->expr)); break;
        case Node::PRINT: {
            Value v=eval(n->expr);
            if(v.type!=Value::VOID) outputs_.push_back(format(v));
            break;
        }
        case Node::RETURN: {
            ReturnSignal r; r.value=n->expr? eval(n->expr) : Value::makeVoid(); throw r;
        }
        case Node::IF:
            if(truthy(eval(n->cond))) execBlock(n->thenBranch);
            else if(n->elseBranch) execBlock(n->elseBranch);
            break;
        case Node::WHILE: {
            long long guard=0;
            while(truthy(eval(n->cond))){
                if(++guard>1000000) throw RuntimeFailure{"Loop iteration limit exceeded"};
                execBlock(n->body);
            }
            break;
        }
        case Node::DOWHILE: {
            long long guard=0;
            do {
                if(++guard>1000000) throw RuntimeFailure{"Loop iteration limit exceeded"};
                execBlock(n->body);
            } while(truthy(eval(n->cond)));
            break;
        }
        case Node::FOR: {
            if(n->init) exec(n->init);
            long long guard=0;
            while(!n->cond || truthy(eval(n->cond))){
                if(++guard>1000000) throw RuntimeFailure{"Loop iteration limit exceeded"};
                execBlock(n->body);
                if(n->incr){
                    if(n->incr->kind==Node::ASSIGN) exec(n->incr);
                    else (void)eval(n->incr);
                }
            }
            break;
        }
        case Node::BLOCK: execBlock(n); break;
        default: break;
    }
}

void Interpreter::execBlock(const NodePtr& n){
    if(!n) return;
    if(n->kind==Node::BLOCK){
        scopes_.push_back(std::map<std::string,Value>());
        for(size_t i=0;i<n->statements.size();i++) exec(n->statements[i]);
        scopes_.pop_back();
    } else exec(n);
}

void Interpreter::execStatements(const std::vector<NodePtr>& stmts){
    for(size_t i=0;i<stmts.size();i++) exec(stmts[i]);
}

std::vector<std::string> Interpreter::run(const NodePtr& ast){
    scopes_.clear(); functions_.clear(); classes_.clear();
    outputs_.clear(); errors_.clear(); callDepth_=0;
    scopes_.push_back(std::map<std::string,Value>());
    if(ast && ast->kind==Node::PROGRAM){
        for(size_t i=0;i<ast->statements.size();i++){
            NodePtr n=ast->statements[i];
            if(n->kind==Node::FUNCTION) functions_[n->name]=n;
            else if(n->kind==Node::CLASSDECL) classes_[n->name]=n;
        }
    }
    try {
        if(ast && ast->kind==Node::PROGRAM) execStatements(ast->statements);
        else exec(ast);
    } catch(ReturnSignal&){ /* top-level return ends execution */ }
    catch(RuntimeFailure& e){ errors_.push_back(e.message); }
    catch(const std::exception& e){ errors_.push_back(e.what()); }
    scopes_.clear();
    return outputs_;
}
