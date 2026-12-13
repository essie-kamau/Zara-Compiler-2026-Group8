#include "sdt.h"

std::string SdtGenerator::newTemp(){ return "t" + std::to_string(++tempCounter_); }
std::string SdtGenerator::newLabel(){ return "L" + std::to_string(++labelCounter_); }

std::vector<std::string> SdtGenerator::generate(const NodePtr& ast){
    code_.clear(); tempCounter_=0; labelCounter_=0;
    if(ast && ast->kind==Node::PROGRAM){ for(auto& s: ast->statements) stmt(s); }
    else if(ast) stmt(ast);
    return code_;
}

std::string SdtGenerator::expr(const NodePtr& n){
    if(!n) return "";
    switch(n->kind){
        case Node::LITERAL: return n->name;
        case Node::IDENT: return n->name;
        case Node::UNARYOP: { std::string p=expr(n->operand); std::string t=newTemp(); code_.push_back(t+" = "+n->op+" "+p); return t; }
        case Node::BINOP: {
            std::string l=expr(n->left), r=expr(n->right);
            std::string t=newTemp();
            code_.push_back(t+" = "+l+" "+n->op+" "+r);
            return t;
        }
        case Node::CALL: {
            std::vector<std::string> ps;
            for(auto& a: n->args) ps.push_back(expr(a));
            std::string t=newTemp();
            std::string s=t+" = call "+n->name+"(";
            for(size_t i=0;i<ps.size();i++){ if(i) s+=", "; s+=ps[i]; }
            s+=")";
            code_.push_back(s);
            return t;
        }
        case Node::INDEX: { std::string b=expr(n->left), ix=expr(n->indexExpr); std::string t=newTemp(); code_.push_back(t+" = "+b+"["+ix+"]"); return t; }
        case Node::MEMBER: { std::string o=expr(n->left); std::string t=newTemp(); code_.push_back(t+" = "+o+"."+n->name); return t; }
        case Node::NEWOBJ: { std::string t=newTemp(); code_.push_back(t+" = new "+n->name+"()"); return t; }
        default: return "";
    }
}

void SdtGenerator::stmt(const NodePtr& n){
    if(!n) return;
    switch(n->kind){
        case Node::VARDECL: {
            if(n->init){ std::string p=expr(n->init); code_.push_back(n->name+" = "+p); }
            else code_.push_back(n->name+" = 0");
            break;
        }
        case Node::ASSIGN: { std::string p=expr(n->expr); code_.push_back(n->name+" = "+p); break; }
        case Node::PRINT: { std::string p=expr(n->expr); code_.push_back("print "+p); break; }
        case Node::RETURN: { std::string p=n->expr? expr(n->expr) : ""; code_.push_back("return "+p); break; }
        case Node::IF: {
            std::string c=expr(n->cond);
            std::string elseL=newLabel(), endL=newLabel();
            code_.push_back("if "+c+" == 0 goto "+(n->elseBranch? elseL : endL));
            block(n->thenBranch);
            code_.push_back("goto "+endL);
            if(n->elseBranch){ code_.push_back(elseL+":"); block(n->elseBranch); }
            code_.push_back(endL+":");
            break;
        }
        case Node::WHILE: {
            std::string startL=newLabel(), endL=newLabel();
            code_.push_back(startL+":");
            std::string c=expr(n->cond);
            code_.push_back("if "+c+" == 0 goto "+endL);
            block(n->body);
            code_.push_back("goto "+startL);
            code_.push_back(endL+":");
            break;
        }
        case Node::DOWHILE: {
            std::string startL=newLabel(), endL=newLabel();
            code_.push_back(startL+":");
            block(n->body);
            std::string c=expr(n->cond);
            code_.push_back("if "+c+" != 0 goto "+startL);
            code_.push_back(endL+":");
            break;
        }
        case Node::FOR: {
            if(n->init) stmt(n->init);
            std::string startL=newLabel(), incrL=newLabel(), endL=newLabel();
            code_.push_back(startL+":");
            if(n->cond){ std::string c=expr(n->cond); code_.push_back("if "+c+" == 0 goto "+endL); }
            block(n->body);
            code_.push_back(incrL+":");
            if(n->incr) stmt(n->incr);
            code_.push_back("goto "+startL);
            code_.push_back(endL+":");
            break;
        }
        case Node::BLOCK: block(n); break;
        case Node::FUNCTION: {
            code_.push_back(n->name+":");
            block(n->body);
            break;
        }
        case Node::CLASSDECL: {
            code_.push_back("class "+n->name+":");
            block(n->body);
            break;
        }
        default: break;
    }
}

void SdtGenerator::block(const NodePtr& n){
    if(!n) return;
    if(n->kind==Node::BLOCK){ for(auto& s: n->statements) stmt(s); }
    else stmt(n);
}
