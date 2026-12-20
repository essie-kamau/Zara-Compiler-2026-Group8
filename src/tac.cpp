#include "tac.h"

std::string TacInstr::toString() const {
    if(op=="label") return result+":";
    if(op=="class") return "class "+arg1+":";
    if(op=="goto") return "goto "+arg1;
    if(op=="ifgoto") return "if_false "+arg1+" goto "+arg2;
    if(op=="if_true") return "if_true "+arg1+" goto "+arg2;
    if(op=="print") return "print "+arg1;
    if(op=="ret") return arg1.empty() ? "return" : "return "+arg1;
    if(op=="call") return result+" = call "+arg1+"("+arg2+")";
    if(op=="new") return result+" = new "+arg1+"()";
    if(op=="index") return result+" = "+arg1+"["+arg2+"]";
    if(op=="member") return result+" = "+arg1+"."+arg2;
    if(op=="=") return result+" = "+arg1;
    if(arg2.empty() && (op=="-" || op=="+")) return result+" = "+op+arg1;
    return result+" = "+arg1+" "+op+" "+arg2;
}

std::string TacGenerator::newTemp(){ return "t" + std::to_string(++tempCounter_); }
std::string TacGenerator::newLabel(){ return "L" + std::to_string(++labelCounter_); }

void TacGenerator::emit(const std::string& op, const std::string& a1, const std::string& a2, const std::string& res){
    TacInstr t; t.op=op; t.arg1=a1; t.arg2=a2; t.result=res; code_.push_back(t);
}

std::vector<TacInstr> TacGenerator::generate(const NodePtr& ast){
    code_.clear(); tempCounter_=0; labelCounter_=0;
    if(ast && ast->kind==Node::PROGRAM){ for(auto& s: ast->statements) stmt(s); }
    else if(ast) stmt(ast);
    return code_;
}

std::string TacGenerator::expr(const NodePtr& n){
    if(!n) return "";
    switch(n->kind){
        case Node::LITERAL: return n->name;
        case Node::IDENT: return n->name;
        case Node::UNARYOP: { std::string p=expr(n->operand); std::string t=newTemp(); emit(n->op,p,"",t); return t; }
        case Node::BINOP: {
            std::string l=expr(n->left), r=expr(n->right);
            std::string t=newTemp(); emit(n->op,l,r,t); return t;
        }
        case Node::CALL: {
            std::string params;
            for(size_t i=0;i<n->args.size();i++){ if(i) params+=", "; params+=expr(n->args[i]); }
            std::string t=newTemp(); emit("call",n->name,params,t); return t;
        }
        case Node::INDEX: { std::string b=expr(n->left), ix=expr(n->indexExpr); std::string t=newTemp(); emit("index",b,ix,t); return t; }
        case Node::MEMBER: { std::string o=expr(n->left); std::string t=newTemp(); emit("member",o,n->name,t); return t; }
        case Node::NEWOBJ: { std::string t=newTemp(); emit("new",n->name,"",t); return t; }
        default: return "";
    }
}

void TacGenerator::stmt(const NodePtr& n){
    if(!n) return;
    switch(n->kind){
        case Node::VARDECL: {
            if(n->init){ std::string p=expr(n->init); emit("=",p,"",n->name); }
            else emit("=","0","",n->name);
            break;
        }
        case Node::ASSIGN: { std::string p=expr(n->expr); emit("=",p,"",n->name); break; }
        case Node::PRINT: { std::string p=expr(n->expr); emit("print",p,"",""); break; }
        case Node::RETURN: { std::string p=n->expr? expr(n->expr) : ""; emit("ret",p,"",""); break; }
        case Node::IF: {
            std::string c=expr(n->cond);
            std::string elseL=newLabel(), endL=newLabel();
            emit("ifgoto",c,(n->elseBranch? elseL : endL),"");
            block(n->thenBranch);
            emit("goto",endL,"","");
            if(n->elseBranch){ emit("label","","",elseL); block(n->elseBranch); }
            emit("label","","",endL);
            break;
        }
        case Node::WHILE: {
            std::string startL=newLabel(), endL=newLabel();
            emit("label","","",startL);
            std::string c=expr(n->cond);
            emit("ifgoto",c,endL,"");
            block(n->body);
            emit("goto",startL,"","");
            emit("label","","",endL);
            break;
        }
        case Node::DOWHILE: {
            std::string startL=newLabel(), endL=newLabel();
            emit("label","","",startL);
            block(n->body);
            std::string c=expr(n->cond);
            emit("if_true",c,startL,"");
            emit("label","","",endL);
            break;
        }
        case Node::FOR: {
            if(n->init) stmt(n->init);
            std::string startL=newLabel(), endL=newLabel();
            emit("label","","",startL);
            if(n->cond){ std::string c=expr(n->cond); emit("ifgoto",c,endL,""); }
            block(n->body);
            if(n->incr) stmt(n->incr);
            emit("goto",startL,"","");
            emit("label","","",endL);
            break;
        }
        case Node::BLOCK: block(n); break;
        case Node::FUNCTION: { emit("label","","",n->name); block(n->body); break; }
        case Node::CLASSDECL: { emit("class",n->name,"",""); block(n->body); break; }
        default: break;
    }
}

void TacGenerator::block(const NodePtr& n){
    if(!n) return;
    if(n->kind==Node::BLOCK){ for(auto& s: n->statements) stmt(s); }
    else stmt(n);
}
