#include "lexer.h"
#include <cctype>
#include <regex>
#include <unordered_set>

std::string tokenTypeName(TokenType t) {
    switch (t) {
        case TokenType::KEYWORD: return "KEYWORD";
        case TokenType::DATATYPE: return "DATATYPE";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::INTEGER_LITERAL: return "INTEGER_LITERAL";
        case TokenType::FLOAT_LITERAL: return "FLOAT_LITERAL";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL";
        case TokenType::CHAR_LITERAL: return "CHAR_LITERAL";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::ADD: return "ADD";
        case TokenType::SUB: return "SUB";
        case TokenType::MUL: return "MUL";
        case TokenType::DIV: return "DIV";
        case TokenType::GT: return "GT";
        case TokenType::LT: return "LT";
        case TokenType::GTE: return "GTE";
        case TokenType::LTE: return "LTE";
        case TokenType::EQ: return "EQ";
        case TokenType::NEQ: return "NEQ";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::LBRACKET: return "LBRACKET";
        case TokenType::RBRACKET: return "RBRACKET";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::COMMA: return "COMMA";
        case TokenType::ARROW: return "ARROW";
        case TokenType::DOT: return "DOT";
        case TokenType::EOF_TOKEN: return "EOF";
        case TokenType::ERROR_TOKEN: return "ERROR";
    }
    return "UNKNOWN";
}

static const std::unordered_set<std::string> KEYWORDS = {"if","else","for","do","while","function","class","inherits","method","return","print","new"};
static const std::unordered_set<std::string> DATATYPES = {"Integer","Float","String","Array","Stack"};

bool Lexer::isKeyword(const std::string& w) const { return KEYWORDS.count(w); }
bool Lexer::isDatatype(const std::string& w) const { return DATATYPES.count(w); }

Lexer::Lexer(const std::string& source) : src_(source) {}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> out;
    int line = 1, col = 1;
    size_t pos = 0, n = src_.size();
    auto isIdentStart = [](char c){ return std::isalpha((unsigned char)c) || c=='_'; };
    auto isIdentChar = [](char c){ return std::isalnum((unsigned char)c) || c=='_'; };

    const std::regex intRe(R"(\d+)");
    const std::regex floatRe(R"(\d+\.\d+)");
    const std::regex stringRe(R"("([^"\\]|\\.)*")");
    const std::regex charRe(R"('([^'\\]|\\.)')");
    const std::regex identRe(R"([A-Za-z_][A-Za-z0-9_]*)");

    auto errAt = [&](int l,int c,const std::string& m){ errors_.push_back("Lexical error at "+std::to_string(l)+":"+std::to_string(c)+": "+m); };

    while (pos < n) {
        char c = src_[pos];
        int sl = line, sc = col;
        if (c==' '||c=='\t'||c=='\r') { pos++; col++; continue; }
        if (c=='\n') { pos++; line++; col=1; continue; }
        if (c == '/' && pos + 1 < n && src_[pos + 1] == '/') {
            while (pos < n && src_[pos] != '\n') {
                pos++;
                col++;
            }
            continue;
        }
        if (c=='/' && pos+1<n && src_[pos+1]=='*') {
            size_t start=pos; pos+=2; col+=2;
            bool closed=false;
            while (pos<n) {
                if (src_[pos]=='\n'){ line++; col=1; pos++; continue; }
                if (src_[pos]=='*' && pos+1<n && src_[pos+1]=='/'){ pos+=2; col+=2; closed=true; break; }
                pos++; col++;
            }
            if(!closed) errAt(sl,sc,"unterminated block comment");
            (void)start;
            continue;
        }
        std::string rest = src_.substr(pos);
        std::smatch m;
        if (isIdentStart(c)) {
            std::string w;
            while (pos<n && isIdentChar(src_[pos])) { w+=src_[pos++]; col++; }
            TokenType ty = isDatatype(w)? TokenType::DATATYPE : (isKeyword(w)? TokenType::KEYWORD : TokenType::IDENTIFIER);
            out.push_back({ty,w,sl,sc});
            continue;
        }
        if (std::isdigit((unsigned char)c)) {
            bool isFloat=false; std::string num;
            if (std::regex_search(rest, m, floatRe, std::regex_constants::match_continuous)) { num=m[0].str(); isFloat=true; }
            else if (std::regex_search(rest, m, intRe, std::regex_constants::match_continuous)) { num=m[0].str(); }
            pos += num.size(); col += (int)num.size();
            out.push_back({isFloat?TokenType::FLOAT_LITERAL:TokenType::INTEGER_LITERAL,num,sl,sc});
            continue;
        }
        if (c=='"') {
            size_t j=pos+1; bool closed=false;
            while(j<n){ if(src_[j]=='\\'){ j+=2; continue; } if(src_[j]=='"'){ closed=true; break; } if(src_[j]=='\n') break; j++; }
            if(!closed){ errAt(sl,sc,"unterminated string literal"); pos++; col++; out.push_back({TokenType::ERROR_TOKEN,"\"",sl,sc}); continue; }
            std::string s=src_.substr(pos, j-pos+1);
            if(!std::regex_match(s, stringRe)) errAt(sl,sc,"invalid string literal");
            pos+=s.size(); col+=(int)s.size();
            out.push_back({TokenType::STRING_LITERAL,s,sl,sc});
            continue;
        }
        if (c=='\'') {
            if(pos+2<n && src_[pos+2]=='\''){
                std::string s=src_.substr(pos,3);
                if(std::regex_match(s,charRe)) out.push_back({TokenType::CHAR_LITERAL,s,sl,sc});
                else errAt(sl,sc,"invalid char literal");
                pos+=3; col+=3; continue;
            }
            errAt(sl,sc,"unterminated char literal"); pos++; col++; out.push_back({TokenType::ERROR_TOKEN,"'",sl,sc}); continue;
        }
        auto emit = [&](TokenType ty, const std::string& v){ out.push_back({ty,v,sl,sc}); };
        if (pos+1<n && src_[pos]=='-' && src_[pos+1]=='>') { pos+=2; col+=2; emit(TokenType::ARROW,"->"); continue; }
        if (pos+1<n && src_[pos]=='=' && src_[pos+1]=='=') { pos+=2; col+=2; emit(TokenType::EQ,"=="); continue; }
        if (pos+1<n && src_[pos]=='!' && src_[pos+1]=='=') { pos+=2; col+=2; emit(TokenType::NEQ,"!="); continue; }
        if (pos+1<n && src_[pos]=='>' && src_[pos+1]=='=') { pos+=2; col+=2; emit(TokenType::GTE,">="); continue; }
        if (pos+1<n && src_[pos]=='<' && src_[pos+1]=='=') { pos+=2; col+=2; emit(TokenType::LTE,"<="); continue; }
        pos++; col++;
        switch(c){
            case '=': emit(TokenType::ASSIGN,"="); break;
            case '+': emit(TokenType::ADD,"+"); break;
            case '-': emit(TokenType::SUB,"-"); break;
            case '*': emit(TokenType::MUL,"*"); break;
            case '/': emit(TokenType::DIV,"/"); break;
            case '>': emit(TokenType::GT,">"); break;
            case '<': emit(TokenType::LT,"<"); break;
            case '(': emit(TokenType::LPAREN,"("); break;
            case ')': emit(TokenType::RPAREN,")"); break;
            case '{': emit(TokenType::LBRACE,"{"); break;
            case '}': emit(TokenType::RBRACE,"}"); break;
            case '[': emit(TokenType::LBRACKET,"["); break;
            case ']': emit(TokenType::RBRACKET,"]"); break;
            case ';': emit(TokenType::SEMICOLON,";"); break;
            case ',': emit(TokenType::COMMA,","); break;
            case '.': emit(TokenType::DOT,"."); break;
            default:
                errAt(sl,sc,"unexpected character '"+std::string(1,c)+"'");
                out.push_back({TokenType::ERROR_TOKEN,std::string(1,c),sl,sc});
                break;
        }
    }
    out.push_back({TokenType::EOF_TOKEN,"",line,col});
    return out;
}
