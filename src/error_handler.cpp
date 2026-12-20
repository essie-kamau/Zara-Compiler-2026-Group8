#include "error_handler.h"
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include <cstdlib>

std::string Diagnostic::toString() const {
    std::string s=severity+" ["+phase+"]";
    if(line>0){
        s+=" at "+std::to_string(line)+":"+std::to_string(column)+": ";
    } else s+=": ";
    s+=message;
    return s;
}

void ErrorHandler::add(const std::string& phase, const std::string& message, int line, int column, const std::string& severity){
    Diagnostic d; d.severity=severity; d.phase=phase; d.message=message; d.line=line; d.column=column;
    diagnostics_.push_back(d);
}

void ErrorHandler::parsePosition(const std::string& msg, int& line, int& column){
    line=-1; column=-1;
    size_t at=msg.find(" at ");
    if(at==std::string::npos) return;
    const char* p=msg.c_str()+at+4;
    char* end=NULL;
    long v=std::strtol(p, &end, 10);
    if(end==p) return;
    line=(int)v;
    if(*end==':'){
        long c=std::strtol(end+1, &end, 10);
        column=(int)c;
    }
}

bool ErrorHandler::hasErrors() const {
    for(size_t i=0;i<diagnostics_.size();i++) if(diagnostics_[i].severity=="ERROR") return true;
    return false;
}

int ErrorHandler::count(const std::string& phase) const {
    int n=0;
    for(size_t i=0;i<diagnostics_.size();i++) if(diagnostics_[i].phase==phase) n++;
    return n;
}

std::vector<Diagnostic> ErrorHandler::collect(const std::string& source){
    diagnostics_.clear();
    Lexer lx(source);
    auto toks=lx.tokenize();
    for(size_t i=0;i<lx.errors().size();i++){
        int line, col; parsePosition(lx.errors()[i], line, col);
        add("Lexical", lx.errors()[i], line, col);
    }
    Parser p(toks);
    NodePtr ast;
    try { ast=p.parse(); }
    catch(const std::exception& e){
        int line, col; parsePosition(e.what(), line, col);
        add("Syntax", e.what(), line, col);
    }
    for(size_t i=0;i<p.errors().size();i++){
        int line, col; parsePosition(p.errors()[i], line, col);
        add("Syntax", p.errors()[i], line, col);
    }
    if(ast){
        try {
            SemanticAnalyzer sa;
            auto errs=sa.analyze(ast);
            for(size_t i=0;i<errs.size();i++) add("Semantic", errs[i], -1, -1);
        } catch(const std::exception& e){
            add("Semantic", e.what(), -1, -1);
        }
    }
    return diagnostics_;
}

std::string ErrorHandler::report() const {
    if(diagnostics_.empty()) return "No errors found.\n";
    std::string s;
    for(size_t i=0;i<diagnostics_.size();i++) s+=diagnostics_[i].toString()+"\n";
    s+=std::to_string(diagnostics_.size())+" error(s) found "
       "(Lexical: "+std::to_string(count("Lexical"))+
       ", Syntax: "+std::to_string(count("Syntax"))+
       ", Semantic: "+std::to_string(count("Semantic"))+")\n";
    return s;
}
