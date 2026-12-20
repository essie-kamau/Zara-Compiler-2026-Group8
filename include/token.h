#pragma once
#include <string>

enum class TokenType {
    KEYWORD, DATATYPE, IDENTIFIER,
    INTEGER_LITERAL, FLOAT_LITERAL, STRING_LITERAL, CHAR_LITERAL,
    ASSIGN, ADD, SUB, MUL, DIV, GT, LT, GTE, LTE, EQ, NEQ,
    LPAREN, RPAREN, LBRACE, RBRACE, LBRACKET, RBRACKET,
    SEMICOLON, COMMA, ARROW, DOT,
    EOF_TOKEN, ERROR_TOKEN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
};

std::string tokenTypeName(TokenType t);
