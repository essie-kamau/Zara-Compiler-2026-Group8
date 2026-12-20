#include "bottomup_parser.h"
#include "lexer.h"
#include <map>
#include <set>

static std::map<std::string,int> precedence{{"+",1},{"-",1},{"*",2},{"/",2},{">",0},{"<",0},{">=",0},{"<=",0},{"==",0},{"!=",0}};

bool BottomUpParser::reduce(std::vector<Token>& values, std::vector<Token>& ops){
    if(values.size()<2){ trace_.push_back({"ERROR","insufficient operands"}); return false; }
    Token right=values.back(); values.pop_back();
    Token left=values.back(); values.pop_back();
    Token op=ops.back(); ops.pop_back();
    Token res{TokenType::IDENTIFIER,"("+left.value+op.value+right.value+")",left.line,left.column};
    values.push_back(res);
    trace_.push_back({"REDUCE",op.value});
    return true;
}

bool BottomUpParser::parse(const std::vector<Token>& tokens){
    std::vector<Token> toks;
    for(auto& t: tokens) if(t.type!=TokenType::EOF_TOKEN) toks.push_back(t);
    std::vector<Token> values, ops;
    trace_.clear(); trace_.push_back({"INIT",""});
    size_t i=0;
    while(i<toks.size() || !ops.empty()){
        if(i<toks.size() && (toks[i].type==TokenType::INTEGER_LITERAL||toks[i].type==TokenType::FLOAT_LITERAL||toks[i].type==TokenType::IDENTIFIER)){
            values.push_back(toks[i]);
            trace_.push_back({"SHIFT operand",toks[i].value});
            i++;
        } else if(i<toks.size() && toks[i].type==TokenType::LPAREN){
            ops.push_back(toks[i]); trace_.push_back({"SHIFT (","("}); i++;
        } else if(i<toks.size() && toks[i].type==TokenType::RPAREN){
            while(!ops.empty() && ops.back().type!=TokenType::LPAREN){ if(!reduce(values,ops)) return false; }
            if(ops.empty() || ops.back().type!=TokenType::LPAREN){ trace_.push_back({"ERROR","missing ("}); return false; }
            ops.pop_back(); trace_.push_back({"REDUCE (",")"}); i++;
        } else if(i<toks.size() && (toks[i].type==TokenType::ADD||toks[i].type==TokenType::SUB||toks[i].type==TokenType::MUL||toks[i].type==TokenType::DIV||toks[i].type==TokenType::GT||toks[i].type==TokenType::EQ)){
            if(values.empty() || (i>0 && (toks[i-1].type==TokenType::ADD||toks[i-1].type==TokenType::SUB||toks[i-1].type==TokenType::MUL||toks[i-1].type==TokenType::DIV||toks[i-1].type==TokenType::GT||toks[i-1].type==TokenType::EQ||toks[i-1].type==TokenType::LPAREN))){
                trace_.push_back({"ERROR unexpected operator",toks[i].value}); return false;
            }
            Token op=toks[i];
            while(!ops.empty() && ops.back().type!=TokenType::LPAREN && precedence.count(ops.back().value) && precedence.count(op.value) && precedence[ops.back().value]>=precedence[op.value]){
                if(!reduce(values,ops)) return false;
            }
            ops.push_back(op); trace_.push_back({"SHIFT op",op.value}); i++;
        } else if(i>=toks.size()){
            while(!ops.empty()){
                if(ops.back().type==TokenType::LPAREN){ trace_.push_back({"ERROR","unmatched ("}); return false; }
                if(!reduce(values,ops)) return false;
            }
            break;
        } else {
            trace_.push_back({"ERROR unexpected token",toks[i].value}); return false;
        }
    }
    if(values.size()!=1 || !ops.empty()){ trace_.push_back({"ERROR leftover",""}); return false; }
    trace_.push_back({"ACCEPT",values[0].value});
    return true;
}

std::vector<std::string> bottomUpConflicts(){
    return {
        "Shift/Reduce: dangling else resolved by shifting (else binds to nearest if).",
        "Reduce/Reduce: none in expression grammar."
    };
}

bool parseExpressionBottomUp(const std::string& source, std::vector<std::pair<std::string,std::string>>& traceOut, std::vector<std::string>& errorsOut){
    Lexer lx(source);
    auto toks=lx.tokenize();
    errorsOut=lx.errors();
    if(!errorsOut.empty()) return false;
    BottomUpParser p;
    bool ok=p.parse(toks);
    traceOut=p.trace();
    return ok;
}

bool validateStatementTokens(const std::vector<Token>& tokens, std::vector<std::string>& errorsOut){
    int paren=0, brace=0;
    for(size_t i=0;i<tokens.size();i++){
        auto t=tokens[i];
        if(t.type==TokenType::LPAREN) paren++;
        if(t.type==TokenType::RPAREN){ paren--; if(paren<0){ errorsOut.push_back("Unbalanced ')' at "+std::to_string(t.line)+":"+std::to_string(t.column)); return false; } }
        if(t.type==TokenType::LBRACE) brace++;
        if(t.type==TokenType::RBRACE){ brace--; if(brace<0){ errorsOut.push_back("Unbalanced '}' at "+std::to_string(t.line)+":"+std::to_string(t.column)); return false; } }
        if(t.type==TokenType::KEYWORD && t.value=="if"){ if(i+1>=tokens.size()||tokens[i+1].type!=TokenType::LPAREN){ errorsOut.push_back("'if' must be followed by '('"); return false; } }
        if(t.type==TokenType::KEYWORD && t.value=="else"){ if(i==0||tokens[i-1].type!=TokenType::RBRACE){ errorsOut.push_back("'else' without matching 'if'"); } }
        if(t.type==TokenType::KEYWORD && t.value=="do"){ if(i+1>=tokens.size()||tokens[i+1].type!=TokenType::LBRACE){ errorsOut.push_back("'do' must be followed by '{'"); return false; } }
        if(t.type==TokenType::KEYWORD && t.value=="while"){ if(i+1>=tokens.size()||tokens[i+1].type!=TokenType::LPAREN){ errorsOut.push_back("'while' must be followed by '('"); return false; } }
        if(t.type==TokenType::KEYWORD && t.value=="for"){ if(i+1>=tokens.size()||tokens[i+1].type!=TokenType::LPAREN){ errorsOut.push_back("'for' must be followed by '('"); return false; } }
    }
    if(paren!=0){ errorsOut.push_back("Unbalanced '('"); return false; }
    if(brace!=0){ errorsOut.push_back("Unbalanced '{'"); return false; }
    return true;
}
