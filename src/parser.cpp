#include "parser.h"
#include "lexer.h"

static NodePtr makeNode(Node::Kind k){ auto n=std::make_shared<Node>(); n->kind=k; return n; }

Parser::Parser(const std::vector<Token>& tokens) : tokens_(tokens), pos_(0) {}
Token& Parser::current(){ return tokens_[pos_]; }
void Parser::advance(){ if(pos_+1<tokens_.size()) pos_++; }
Token Parser::expect(TokenType t, const std::string& val){
    Token tok=current();
    if(tok.type!=t || (!val.empty() && tok.value!=val)) throw ParseError("Expected "+tokenTypeName(t)+" "+val, tok);
    advance(); return tok;
}
NodePtr Parser::parse(){
    auto prog=makeNode(Node::PROGRAM);
    while(current().type!=TokenType::EOF_TOKEN){
        size_t before=pos_;
        try { prog->statements.push_back(parseTopLevel()); }
        catch(const ParseError& e){ errors_.push_back(e.what()); synchronize(); }
        if(pos_==before) advance(); // guarantee progress (recovery safety)
    }
    return prog;
}
void Parser::synchronize(){
    while(current().type!=TokenType::EOF_TOKEN){
        if(current().type==TokenType::SEMICOLON){ advance(); return; }
        if(current().type==TokenType::RBRACE) return;
        advance();
    }
}
NodePtr Parser::parseTopLevel(){
    if(current().type==TokenType::KEYWORD && current().value=="function") return parseFunction();
    if(current().type==TokenType::KEYWORD && current().value=="class") return parseClass();
    if(current().type==TokenType::DATATYPE) return parseVarDecl();
    if(current().type==TokenType::IDENTIFIER && pos_+1<tokens_.size() && tokens_[pos_+1].type==TokenType::IDENTIFIER) return parseVarDecl();
    return parseStatement();
}
NodePtr Parser::parseFunction(){
    expect(TokenType::KEYWORD,"function");
    std::string name=expect(TokenType::IDENTIFIER).value;
    expect(TokenType::LPAREN);
    auto params=parseParams();
    expect(TokenType::RPAREN);
    expect(TokenType::ARROW);
    std::string ret=expect(TokenType::DATATYPE).value;
    auto body=parseBlock();
    auto n=makeNode(Node::FUNCTION); n->name=name; n->params=params; n->retType=ret; n->body=body; return n;
}
std::vector<std::pair<std::string,std::string>> Parser::parseParams(){
    std::vector<std::pair<std::string,std::string>> out;
    if(current().type==TokenType::RPAREN) return out;
    while(true){
        std::string dt=expect(TokenType::DATATYPE).value;
        std::string nm=expect(TokenType::IDENTIFIER).value;
        out.push_back({dt,nm});
        if(current().type==TokenType::COMMA){ advance(); continue; }
        break;
    }
    return out;
}
NodePtr Parser::parseClass(){
    expect(TokenType::KEYWORD,"class");
    std::string name=expect(TokenType::IDENTIFIER).value;
    bool hasParent=false;
    std::string parent;
    if(current().type==TokenType::KEYWORD && current().value=="inherits"){ advance(); parent=expect(TokenType::IDENTIFIER).value; hasParent=true; }
    auto body=parseBlock();
    auto n=makeNode(Node::CLASSDECL); n->name=name; n->hasParentClass=hasParent; n->parentClass=parent; n->body=body; return n;
}
NodePtr Parser::parseVarDecl(){
    std::string dt;
    if(current().type==TokenType::DATATYPE || current().type==TokenType::IDENTIFIER){ dt=current().value; advance(); }
    else dt=expect(TokenType::DATATYPE).value;
    std::string nm=expect(TokenType::IDENTIFIER).value;
    NodePtr init=nullptr;
    if(current().type==TokenType::ASSIGN){ advance(); init=parseExpr(); }
    expect(TokenType::SEMICOLON);
    auto n=makeNode(Node::VARDECL); n->name=nm; n->dataType=dt; n->init=init; return n;
}
NodePtr Parser::parseVarDeclNoSemi(){
    std::string dt=expect(TokenType::DATATYPE).value;
    std::string nm=expect(TokenType::IDENTIFIER).value;
    NodePtr init=nullptr;
    if(current().type==TokenType::ASSIGN){ advance(); init=parseExpr(); }
    auto n=makeNode(Node::VARDECL); n->name=nm; n->dataType=dt; n->init=init; return n;
}
NodePtr Parser::parseBlock(){
    expect(TokenType::LBRACE);
    auto b=makeNode(Node::BLOCK);
    while(current().type!=TokenType::RBRACE){
        if(current().type==TokenType::EOF_TOKEN) throw ParseError("Unexpected EOF in block", current());
        size_t before=pos_;
        try{
            if(current().type==TokenType::DATATYPE || (current().type==TokenType::IDENTIFIER && pos_+1<tokens_.size() && tokens_[pos_+1].type==TokenType::IDENTIFIER)) b->statements.push_back(parseVarDecl());
            else b->statements.push_back(parseStatement());
        } catch(const ParseError& e){ errors_.push_back(e.what()); synchronize(); }
        if(pos_==before && current().type!=TokenType::RBRACE) advance();
    }
    expect(TokenType::RBRACE);
    return b;
}
NodePtr Parser::parseStatement(){
    Token tok=current();
    if(tok.type==TokenType::KEYWORD){
        if(tok.value=="if") return parseIf();
        if(tok.value=="for") return parseFor();
        if(tok.value=="do") return parseDoWhile();
        if(tok.value=="while") return parseWhile();
        if(tok.value=="return"){ advance(); NodePtr e=nullptr; if(current().type!=TokenType::SEMICOLON) e=parseExpr(); expect(TokenType::SEMICOLON); auto n=makeNode(Node::RETURN); n->expr=e; return n; }
        if(tok.value=="print"){ advance(); expect(TokenType::LPAREN); auto e=parseExpr(); expect(TokenType::RPAREN); expect(TokenType::SEMICOLON); auto n=makeNode(Node::PRINT); n->expr=e; return n; }
        if(tok.value=="method"){ advance(); std::string nm=expect(TokenType::IDENTIFIER).value; expect(TokenType::LPAREN); auto ps=parseParams(); expect(TokenType::RPAREN); auto bd=parseBlock(); auto n=makeNode(Node::FUNCTION); n->name=nm; n->params=ps; n->retType="void"; n->body=bd; return n; }
    }
    if(tok.type==TokenType::IDENTIFIER){
        std::string nm=tok.value; advance();
        if(current().type==TokenType::ASSIGN){ advance(); auto e=parseExpr(); expect(TokenType::SEMICOLON); auto n=makeNode(Node::ASSIGN); n->name=nm; n->expr=e; return n; }
    }
    if(tok.type==TokenType::LBRACE) return parseBlock();
    throw ParseError("Unexpected statement", tok);
}
NodePtr Parser::parseIf(){
    expect(TokenType::KEYWORD,"if");
    expect(TokenType::LPAREN); auto cond=parseExpr(); expect(TokenType::RPAREN);
    auto thenB=parseBlock();
    NodePtr elseB=nullptr;
    if(current().type==TokenType::KEYWORD && current().value=="else"){ advance(); elseB=parseBlock(); }
    auto n=makeNode(Node::IF); n->cond=cond; n->thenBranch=thenB; n->elseBranch=elseB; return n;
}
NodePtr Parser::parseFor(){
    expect(TokenType::KEYWORD,"for");
    expect(TokenType::LPAREN);
    NodePtr init=nullptr;
    if(current().type==TokenType::DATATYPE){ init=parseVarDeclNoSemi(); expect(TokenType::SEMICOLON); }
    else if(current().type==TokenType::IDENTIFIER){ std::string nm=current().value; advance(); expect(TokenType::ASSIGN); auto e=parseExpr(); expect(TokenType::SEMICOLON); auto n=makeNode(Node::ASSIGN); n->name=nm; n->expr=e; init=n; }
    else expect(TokenType::SEMICOLON);
    NodePtr cond=nullptr;
    if(current().type!=TokenType::SEMICOLON) cond=parseExpr();
    expect(TokenType::SEMICOLON);
    NodePtr incr=nullptr;
    if(current().type!=TokenType::RPAREN){
        if(current().type==TokenType::IDENTIFIER){ std::string nm=current().value; advance(); expect(TokenType::ASSIGN); auto e=parseExpr(); auto n=makeNode(Node::ASSIGN); n->name=nm; n->expr=e; incr=n; }
        else incr=parseExpr();
    }
    expect(TokenType::RPAREN);
    auto body=parseBlock();
    auto n=makeNode(Node::FOR); n->init=init; n->cond=cond; n->incr=incr; n->body=body; return n;
}
NodePtr Parser::parseDoWhile(){
    expect(TokenType::KEYWORD,"do");
    auto body=parseBlock();
    expect(TokenType::KEYWORD,"while");
    expect(TokenType::LPAREN); auto cond=parseExpr(); expect(TokenType::RPAREN); expect(TokenType::SEMICOLON);
    auto n=makeNode(Node::DOWHILE); n->body=body; n->cond=cond; return n;
}
NodePtr Parser::parseWhile(){
    expect(TokenType::KEYWORD,"while");
    expect(TokenType::LPAREN); auto cond=parseExpr(); expect(TokenType::RPAREN);
    auto body=parseBlock();
    auto n=makeNode(Node::WHILE); n->body=body; n->cond=cond; return n;
}
NodePtr Parser::parseExpr(){ return parseEquality(); }
NodePtr Parser::parseEquality(){
    auto left=parseRelational();
    while(current().type==TokenType::EQ || current().type==TokenType::NEQ){ std::string op=current().value; advance(); auto r=parseRelational(); auto n=makeNode(Node::BINOP); n->op=op; n->left=left; n->right=r; left=n; }
    return left;
}
NodePtr Parser::parseRelational(){
    auto left=parseAdditive();
    while(current().type==TokenType::GT || current().type==TokenType::LT || current().type==TokenType::GTE || current().type==TokenType::LTE){ std::string op=current().value; advance(); auto r=parseAdditive(); auto n=makeNode(Node::BINOP); n->op=op; n->left=left; n->right=r; left=n; }
    return left;
}
NodePtr Parser::parseAdditive(){
    auto left=parseMultiplicative();
    while(current().type==TokenType::ADD || current().type==TokenType::SUB){ std::string op=current().value; advance(); auto r=parseMultiplicative(); auto n=makeNode(Node::BINOP); n->op=op; n->left=left; n->right=r; left=n; }
    return left;
}
NodePtr Parser::parseMultiplicative(){
    auto left=parsePostfix();
    while(current().type==TokenType::MUL || current().type==TokenType::DIV){ std::string op=current().value; advance(); auto r=parsePostfix(); auto n=makeNode(Node::BINOP); n->op=op; n->left=left; n->right=r; left=n; }
    return left;
}
NodePtr Parser::parsePostfix(){
    auto node=parsePrimary();
    while(true){
        if(current().type==TokenType::DOT){
            advance();
            std::string mem=expect(TokenType::IDENTIFIER).value;
            auto m=makeNode(Node::MEMBER); m->name=mem; m->left=node; node=m;
            if(current().type==TokenType::LPAREN){
                advance();
                auto call=makeNode(Node::CALL); call->name=mem; call->left=node;
                if(current().type!=TokenType::RPAREN){
                    while(true){ call->args.push_back(parseExpr()); if(current().type==TokenType::COMMA){ advance(); continue; } break; }
                }
                expect(TokenType::RPAREN);
                node=call;
            }
        } else if(current().type==TokenType::LBRACKET){
            advance(); auto idx=parseExpr(); expect(TokenType::RBRACKET);
            auto ix=makeNode(Node::INDEX); ix->left=node; ix->indexExpr=idx; node=ix;
        } else if(current().type==TokenType::LPAREN && node->kind==Node::IDENT){
            advance();
            auto call=makeNode(Node::CALL); call->name=node->name;
            if(current().type!=TokenType::RPAREN){
                while(true){ call->args.push_back(parseExpr()); if(current().type==TokenType::COMMA){ advance(); continue; } break; }
            }
            expect(TokenType::RPAREN);
            node=call;
        } else break;
    }
    return node;
}
NodePtr Parser::parsePrimary(){
    Token tok=current();
    if(tok.type==TokenType::INTEGER_LITERAL){ advance(); auto n=makeNode(Node::LITERAL); n->name=tok.value; n->literalType="Integer"; return n; }
    if(tok.type==TokenType::FLOAT_LITERAL){ advance(); auto n=makeNode(Node::LITERAL); n->name=tok.value; n->literalType="Float"; return n; }
    if(tok.type==TokenType::STRING_LITERAL){ advance(); auto n=makeNode(Node::LITERAL); n->name=tok.value; n->literalType="String"; return n; }
    if(tok.type==TokenType::CHAR_LITERAL){ advance(); auto n=makeNode(Node::LITERAL); n->name=tok.value; n->literalType="String"; return n; }
    if(tok.type==TokenType::KEYWORD && tok.value=="new"){ advance(); std::string cn=expect(TokenType::IDENTIFIER).value; expect(TokenType::LPAREN); auto nn=makeNode(Node::NEWOBJ); nn->name=cn; if(current().type!=TokenType::RPAREN){ while(true){ nn->args.push_back(parseExpr()); if(current().type==TokenType::COMMA){ advance(); continue; } break; } } expect(TokenType::RPAREN); return nn; }
    if(tok.type==TokenType::IDENTIFIER){ advance(); auto n=makeNode(Node::IDENT); n->name=tok.value; return n; }
    if(tok.type==TokenType::LPAREN){ advance(); auto e=parseExpr(); expect(TokenType::RPAREN); return e; }
    if(tok.type==TokenType::SUB){ advance(); auto opd=parsePrimary(); auto n=makeNode(Node::UNARYOP); n->op="-"; n->operand=opd; return n; }
    throw ParseError("Expected expression", tok);
}

NodePtr parseSource(const std::string& source){
    Lexer lx(source);
    auto toks=lx.tokenize();
    if(!lx.errors().empty()) throw ParseError("Lexical errors: "+lx.errors()[0], toks[0]);
    Parser p(toks);
    auto ast=p.parse();
    if(!p.errors().empty()) throw ParseError(p.errors()[0], toks[0]);
    return ast;
}
