#pragma once
#include <string>
#include <vector>
#include <memory>
#include "token.h"

struct Node {
    enum Kind { PROGRAM, VARDECL, ASSIGN, IF, FOR, DOWHILE, WHILE, RETURN, PRINT, BLOCK,
                FUNCTION, CLASSDECL, BINOP, UNARYOP, LITERAL, IDENT, CALL, MEMBER, INDEX, NEWOBJ } kind;
    std::string name;
    std::string dataType;
    std::string op;
    std::string literalType;
    std::shared_ptr<Node> init, expr, cond, body, thenBranch, elseBranch, incr, left, right, operand, indexExpr;
    std::vector<std::shared_ptr<Node>> args;
    std::vector<std::pair<std::string,std::string>> params;
    std::vector<std::shared_ptr<Node>> statements;
    bool hasParentClass = false;
    std::string parentClass;
    std::string retType;
};

using NodePtr = std::shared_ptr<Node>;

class ParseError : public std::exception {
public:
    std::string message;
    ParseError(const std::string& m, const Token& t) : message(m + " at " + std::to_string(t.line) + ":" + std::to_string(t.column) + " got '" + t.value + "'") {}
    const char* what() const noexcept override { return message.c_str(); }
};

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    NodePtr parse();
    const std::vector<std::string>& errors() const { return errors_; }
private:
    std::vector<Token> tokens_;
    size_t pos_;
    std::vector<std::string> errors_;
    Token& current();
    void advance();
    Token expect(TokenType t, const std::string& val = "");
    void synchronize();
    NodePtr parseTopLevel();
    NodePtr parseFunction();
    std::vector<std::pair<std::string,std::string>> parseParams();
    NodePtr parseClass();
    NodePtr parseVarDecl();
    NodePtr parseVarDeclNoSemi();
    NodePtr parseBlock();
    NodePtr parseStatement();
    NodePtr parseIf();
    NodePtr parseFor();
    NodePtr parseDoWhile();
    NodePtr parseWhile();
    NodePtr parseExpr();
    NodePtr parseEquality();
    NodePtr parseRelational();
    NodePtr parseAdditive();
    NodePtr parseMultiplicative();
    NodePtr parsePostfix();
    NodePtr parsePrimary();
};

NodePtr parseSource(const std::string& source);
