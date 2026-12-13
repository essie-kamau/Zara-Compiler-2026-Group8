// Integrated Zara compiler - main entry point
#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "sdt.h"
#include "tac.h"
#include "optimizer.h"
#include "oop.h"
#include "codegen.h"
#include "error_handler.h"
#include "interpreter.h"

static std::string readFile(const std::string& path){
    std::ifstream in(path);
    if(!in){ std::cerr<<"Cannot open file: "<<path<<"\n"; exit(1); }
    std::ostringstream oss; oss<<in.rdbuf(); return oss.str();
}

int main(int argc, char* argv[]){
    if(argc<2){ std::cout<<"Usage: zara_compiler <file.zara> [--sdt|--tac|--opt|--oop|--asm|--diag|--run]\n"; return 1; }
    std::string src=readFile(argv[1]);
    if(argc>2 && std::string(argv[2])=="--diag"){
        ErrorHandler h;
        h.collect(src);
        std::cout<<h.report();
        return h.hasErrors()? 1 : 0;
    }
    Lexer lx(src);
    auto toks=lx.tokenize();
    if(!lx.errors().empty()){
        std::cout<<"Lexical errors:\n";
        for(auto& e: lx.errors()) std::cout<<"  "<<e<<"\n";
    } else {
        std::cout<<"Lexical analysis: "<<toks.size()<<" tokens\n";
    }
    try{
        Parser p(toks);
        auto ast=p.parse();
        std::cout<<"Syntax analysis (top-down): OK, "<<ast->statements.size()<<" top-level statements\n";
    } catch(const std::exception& e){
        std::cout<<"Syntax error: "<<e.what()<<"\n"; return 1;
    }
    try{
        auto ast=parseSource(src);
        SemanticAnalyzer sa;
        auto errs=sa.analyze(ast);
        if(errs.empty()) std::cout<<"Semantic analysis: OK\n";
        else {
            std::cout<<"Semantic errors:\n";
            for(auto& e: errs) std::cout<<"  "<<e<<"\n";
        }
        if(errs.empty()){
            std::string mode = argc>2 ? argv[2] : "";
            if(mode=="--sdt"){
                SdtGenerator gen;
                std::cout<<"Syntax-directed translation:\n";
                for(auto& line: gen.generate(ast)) std::cout<<"  "<<line<<"\n";
            } else if(mode=="--tac" || mode=="--opt" || mode=="--asm"){
                TacGenerator gen;
                auto tac=gen.generate(ast);
                if(mode=="--tac"){ std::cout<<"Three-address code:\n"; for(auto& t: tac) std::cout<<"  "<<t.toString()<<"\n"; }
                else {
                    Optimizer opt; tac=opt.optimize(tac);
                    if(mode=="--opt"){ std::cout<<"Optimized TAC:\n"; for(auto& t: tac) std::cout<<"  "<<t.toString()<<"\n"; }
                    else { MachineCodeGenerator mc; std::cout<<"Machine code:\n"; for(auto& line: mc.generate(tac)) std::cout<<"  "<<line<<"\n"; }
                }
            } else if(mode=="--oop"){
                OopCodeGenerator gen;
                std::cout<<"Object-oriented code:\n";
                for(auto& line: gen.generate(ast)) std::cout<<"  "<<line<<"\n";
            } else if(mode=="--run"){
                Interpreter interp;
                auto out=interp.run(ast);
                std::cout<<"Program output:\n";
                for(auto& line: out) std::cout<<line<<"\n";
                if(!interp.errors().empty()){
                    for(auto& e: interp.errors()) std::cout<<"Runtime error: "<<e<<"\n";
                    return 1;
                }
            }
        }
    } catch(const std::exception& e){
        std::cout<<"Error: "<<e.what()<<"\n"; return 1;
    }
    return 0;
}
