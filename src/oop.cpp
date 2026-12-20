#include "oop.h"
#include <set>

std::string OopCodeGenerator::newTemp(){ return "t" + std::to_string(++tempCounter_); }
std::string OopCodeGenerator::newLabel(){ return "L" + std::to_string(++labelCounter_); }

int OopCodeGenerator::typeSize(const std::string& dt){
    (void)dt;
    return 8;
}

int OopCodeGenerator::parentSize(const std::string& cls){
    std::map<std::string,ClassInfo>::iterator it=classes_.find(cls);
    if(it==classes_.end()) return 0;
    ClassInfo& c=it->second;
    int base=0;
    if(!c.parent.empty()) base=parentSize(c.parent)+(int)classes_[c.parent].fields.size()*typeSize("");
    return base;
}

int OopCodeGenerator::fieldOffset(const std::string& cls, const std::string& field){
    int off=0;
    std::string cur=cls;
    while(!cur.empty()){
        std::map<std::string,ClassInfo>::iterator it=classes_.find(cur);
        if(it==classes_.end()) return -1;
        int base = it->second.parent.empty()? 0 : parentSize(it->second.parent) + (int)classes_[it->second.parent].fields.size()*typeSize("");
        for(size_t i=0;i<it->second.fields.size();i++){
            if(it->second.fields[i].second==field) return base + (int)i*typeSize(it->second.fields[i].first);
        }
        cur=it->second.parent;
    }
    (void)off;
    return -1;
}

static std::string initialOf(const std::string& dt){
    if(dt=="Integer") return "I";
    if(dt=="Float") return "F";
    if(dt=="String") return "S";
    if(dt=="Array") return "A";
    if(dt=="Stack") return "K";
    return "U";
}

std::string OopCodeGenerator::mangle(const MethodSig& m){
    std::string s=m.name+"__";
    for(size_t i=0;i<m.params.size();i++){ if(i) s+="_"; s+=initialOf(m.params[i].first); }
    return s;
}

std::string OopCodeGenerator::paramsText(const std::vector<std::pair<std::string,std::string> >& ps){
    std::string s;
    for(size_t i=0;i<ps.size();i++){ if(i) s+=", "; s+=ps[i].first+" "+ps[i].second; }
    return s;
}

void OopCodeGenerator::collectClasses(const NodePtr& ast){
    classes_.clear();
    if(!ast || ast->kind!=Node::PROGRAM) return;
    for(size_t i=0;i<ast->statements.size();i++){
        NodePtr n=ast->statements[i];
        if(n->kind!=Node::CLASSDECL) continue;
        ClassInfo c; c.name=n->name; c.parent=n->hasParentClass? n->parentClass : "";
        c.ownFieldOffset=0; c.totalSize=0;
        if(n->body) for(size_t k=0;k<n->body->statements.size();k++){
            NodePtr m=n->body->statements[k];
            if(m->kind==Node::VARDECL) c.fields.push_back(std::make_pair(m->dataType, m->name));
            else if(m->kind==Node::FUNCTION){
                MethodSig ms; ms.name=m->name; ms.ret=m->retType; ms.params=m->params; ms.node=m; ms.definingClass=n->name; ms.slot=-1;
                c.methods.push_back(ms);
            }
        }
        classes_[n->name]=c;
    }
    // ownFieldOffset / totalSize now that all classes are known
    for(std::map<std::string,ClassInfo>::iterator it=classes_.begin(); it!=classes_.end(); ++it){
        int base=it->second.parent.empty()? 0 : parentSize(it->second.parent) + (int)classes_[it->second.parent].fields.size()*typeSize("");
        it->second.ownFieldOffset=base;
        it->second.totalSize=base + (int)it->second.fields.size()*typeSize("");
    }
    // Mangling: only classes with overloaded names get suffixes.
    for(std::map<std::string,ClassInfo>::iterator it=classes_.begin(); it!=classes_.end(); ++it){
        std::map<std::string,int> counts;
        for(size_t k=0;k<it->second.methods.size();k++) counts[it->second.methods[k].name]++;
        for(size_t k=0;k<it->second.methods.size();k++){
            MethodSig& m=it->second.methods[k];
            m.mangled = counts[m.name]>1 ? mangle(m) : m.name;
        }
    }
}

std::vector<std::string> OopCodeGenerator::generate(const NodePtr& ast){
    code_.clear(); tempCounter_=0; labelCounter_=0; varClass_.clear();
    collectClasses(ast);
    if(!ast) return code_;
    if(ast->kind==Node::PROGRAM){
        for(size_t i=0;i<ast->statements.size();i++){
            NodePtr n=ast->statements[i];
            if(n->kind==Node::CLASSDECL){
                std::map<std::string,ClassInfo>::iterator it=classes_.find(n->name);
                if(it!=classes_.end()) emitClass(it->second);
            } else stmt(n);
        }
    } else stmt(ast);
    return code_;
}

void OopCodeGenerator::emitClass(const ClassInfo& c){
    code_.push_back("// class "+c.name+(c.parent.empty()? std::string("") : " : "+c.parent)+" (size "+std::to_string(c.totalSize)+")");
    code_.push_back("struct "+c.name+" {");
    if(!c.parent.empty()) code_.push_back("  "+c.parent+" base;            // offset 0, size "+std::to_string(parentSize(c.parent)+(int)classes_[c.parent].fields.size()*typeSize("")));
    for(size_t i=0;i<c.fields.size();i++)
        code_.push_back("  "+c.fields[i].first+" "+c.fields[i].second+";   // offset "+std::to_string(c.ownFieldOffset+(int)i*typeSize(c.fields[i].first)));
    // vtable slots: inherited order, overrides keep the parent slot.
    std::vector<MethodSig> slots;
    if(!c.parent.empty()){
        std::map<std::string,ClassInfo>::iterator pit=classes_.find(c.parent);
        if(pit!=classes_.end()){
            // walk ancestors collecting method names in order
            std::vector<std::string> chain;
            std::string cur=c.parent;
            while(!cur.empty()){ chain.push_back(cur); cur=classes_[cur].parent; }
            for(int a=(int)chain.size()-1;a>=0;a--){
                ClassInfo& anc=classes_[chain[a]];
                for(size_t k=0;k<anc.methods.size();k++){
                    bool exists=false;
                    for(size_t s=0;s<slots.size();s++) if(slots[s].name==anc.methods[k].name) exists=true;
                    if(!exists){ MethodSig ms=anc.methods[k]; ms.slot=(int)slots.size(); slots.push_back(ms); }
                }
            }
        }
    }
    for(size_t k=0;k<c.methods.size();k++){
        MethodSig ms=c.methods[k];
        int slot=-1;
        for(size_t s=0;s<slots.size();s++) if(slots[s].name==ms.name) slot=(int)s;
        if(slot>=0){ ms.slot=slot; slots[slot]=ms; }
        else { ms.slot=(int)slots.size(); slots.push_back(ms); }
    }
    for(size_t k=0;k<c.methods.size();k++){
        const MethodSig& m=c.methods[k];
        bool overrides=false;
        if(!c.parent.empty()){
            std::string cur=c.parent;
            while(!cur.empty()){
                ClassInfo& anc=classes_[cur];
                for(size_t a=0;a<anc.methods.size();a++) if(anc.methods[a].name==m.name) overrides=true;
                cur=anc.parent;
            }
        }
        int slot=0;
        for(size_t s=0;s<slots.size();s++) if(slots[s].name==m.name && slots[s].definingClass==c.name) slot=(int)s;
        code_.push_back("  "+m.ret+" "+m.mangled+"("+paramsText(m.params)+");   // vtable slot "+std::to_string(slot)+(overrides? " (overrides "+c.parent+"::"+m.name+")" : ""));
    }
    code_.push_back("};");
    std::string vt=c.name+"_vtable = {";
    for(size_t s=0;s<slots.size();s++){ if(s) vt+=", "; vt+=slots[s].definingClass+"_"+slots[s].mangled; }
    vt+=" };";
    code_.push_back(vt);
    for(size_t k=0;k<c.methods.size();k++) emitMethod(c.name, c.methods[k]);
    code_.push_back("");
}

void OopCodeGenerator::emitMethod(const std::string& cls, const MethodSig& m){
    code_.push_back(m.ret+" "+cls+"::"+m.mangled+"("+paramsText(m.params)+") {");
    if(m.node) block(m.node->body);
    code_.push_back("}");
}

std::string OopCodeGenerator::argsText(const std::vector<std::shared_ptr<Node> >& args, std::vector<std::string>& places){
    std::string s;
    for(size_t i=0;i<args.size();i++){ if(i) s+=", "; std::string p=expr(args[i]); places.push_back(p); s+=p; }
    return s;
}

std::string OopCodeGenerator::expr(const NodePtr& n){
    if(!n) return "";
    switch(n->kind){
        case Node::LITERAL: return n->name;
        case Node::IDENT: return n->name;
        case Node::UNARYOP: { std::string p=expr(n->operand); std::string t=newTemp(); code_.push_back(t+" = "+n->op+p+";"); return t; }
        case Node::BINOP: { std::string l=expr(n->left), r=expr(n->right); std::string t=newTemp(); code_.push_back(t+" = "+l+" "+n->op+" "+r+";"); return t; }
        case Node::CALL: {
            std::vector<std::string> places;
            std::string args=argsText(n->args, places);
            std::string t=newTemp();
            if(n->left && n->left->kind==Node::MEMBER){
                std::string obj=expr(n->left->left);
                code_.push_back(t+" = "+obj+"."+n->name+"("+args+");   // virtual dispatch via vtable");
            } else {
                code_.push_back(t+" = "+n->name+"("+args+");");
            }
            return t;
        }
        case Node::INDEX: { std::string b=expr(n->left), ix=expr(n->indexExpr); std::string t=newTemp(); code_.push_back(t+" = "+b+"["+ix+"];"); return t; }
        case Node::MEMBER: {
            std::string o=expr(n->left);
            std::string t=newTemp();
            int off=-1;
            if(n->left->kind==Node::IDENT){
                std::map<std::string,std::string>::iterator vc=varClass_.find(o);
                if(vc!=varClass_.end()) off=fieldOffset(vc->second, n->name);
            }
            code_.push_back(t+" = "+o+"."+n->name+(off>=0? "   // offset "+std::to_string(off) : std::string("")));
            return t;
        }
        case Node::NEWOBJ: {
            std::vector<std::string> places;
            std::string args=argsText(n->args, places);
            std::string t=newTemp();
            int sz=classes_.count(n->name)? classes_[n->name].totalSize : 0;
            code_.push_back(t+" = new "+n->name+"("+args+");   // vtable = "+n->name+"_vtable, size "+std::to_string(sz));
            return t;
        }
        default: return "";
    }
}

void OopCodeGenerator::stmt(const NodePtr& n){
    if(!n) return;
    switch(n->kind){
        case Node::VARDECL: {
            if(n->init){
                if(n->init->kind==Node::NEWOBJ){
                    varClass_[n->name]=n->init->name;
                    std::vector<std::string> places;
                    std::string args=argsText(n->init->args, places);
                    int sz=classes_.count(n->init->name)? classes_[n->init->name].totalSize : 0;
                    code_.push_back(n->name+" = new "+n->init->name+"("+args+");   // vtable = "+n->init->name+"_vtable, size "+std::to_string(sz));
                } else {
                    std::string p=expr(n->init);
                    code_.push_back(n->name+" = "+p+";");
                }
            } else code_.push_back(n->name+" = 0;");
            break;
        }
        case Node::ASSIGN: {
            if(n->expr && n->expr->kind==Node::NEWOBJ){
                varClass_[n->name]=n->expr->name;
                std::vector<std::string> places;
                std::string args=argsText(n->expr->args, places);
                int sz=classes_.count(n->expr->name)? classes_[n->expr->name].totalSize : 0;
                code_.push_back(n->name+" = new "+n->expr->name+"("+args+");   // vtable = "+n->expr->name+"_vtable, size "+std::to_string(sz));
            } else { std::string p=expr(n->expr); code_.push_back(n->name+" = "+p+";"); }
            break;
        }
        case Node::PRINT: { std::string p=expr(n->expr); code_.push_back("print("+p+");"); break; }
        case Node::RETURN: { std::string p=n->expr? expr(n->expr) : ""; code_.push_back(n->expr? "return "+p+";" : "return;"); break; }
        case Node::IF: {
            std::string c=expr(n->cond);
            std::string elseL=newLabel(), endL=newLabel();
            code_.push_back("if ("+c+" == 0) goto "+(n->elseBranch? elseL : endL)+";");
            block(n->thenBranch);
            code_.push_back("goto "+endL+";");
            if(n->elseBranch){ code_.push_back(elseL+":"); block(n->elseBranch); }
            code_.push_back(endL+":");
            break;
        }
        case Node::WHILE: {
            std::string startL=newLabel(), endL=newLabel();
            code_.push_back(startL+":");
            std::string c=expr(n->cond);
            code_.push_back("if ("+c+" == 0) goto "+endL+";");
            block(n->body);
            code_.push_back("goto "+startL+";");
            code_.push_back(endL+":");
            break;
        }
        case Node::DOWHILE: {
            std::string startL=newLabel(), endL=newLabel();
            code_.push_back(startL+":");
            block(n->body);
            std::string c=expr(n->cond);
            code_.push_back("if ("+c+" != 0) goto "+startL+";");
            code_.push_back(endL+":");
            break;
        }
        case Node::FOR: {
            if(n->init) stmt(n->init);
            std::string startL=newLabel(), endL=newLabel();
            code_.push_back(startL+":");
            if(n->cond){ std::string c=expr(n->cond); code_.push_back("if ("+c+" == 0) goto "+endL+";"); }
            block(n->body);
            if(n->incr) stmt(n->incr);
            code_.push_back("goto "+startL+";");
            code_.push_back(endL+":");
            break;
        }
        case Node::BLOCK: block(n); break;
        case Node::FUNCTION: {
            code_.push_back(n->retType+" "+n->name+"("+paramsText(n->params)+") {");
            block(n->body);
            code_.push_back("}");
            break;
        }
        case Node::CLASSDECL: {
            std::map<std::string,ClassInfo>::iterator it=classes_.find(n->name);
            if(it!=classes_.end()) emitClass(it->second);
            break;
        }
        default: break;
    }
}

void OopCodeGenerator::block(const NodePtr& n){
    if(!n) return;
    if(n->kind==Node::BLOCK){ for(size_t i=0;i<n->statements.size();i++) stmt(n->statements[i]); }
    else stmt(n);
}
