"""Lexical analyzer for the Zara programming language (Week 2)."""

from __future__ import annotations

import re
from dataclasses import dataclass
from enum import Enum
from typing import List, Optional


class TokenType(Enum):
    # Keywords
    KEYWORD = "KEYWORD"
    # Data types
    DATATYPE = "DATATYPE"
    # Identifiers
    IDENTIFIER = "IDENTIFIER"
    # Literals
    INTEGER_LITERAL = "INTEGER_LITERAL"
    FLOAT_LITERAL = "FLOAT_LITERAL"
    STRING_LITERAL = "STRING_LITERAL"
    # Operators
    ASSIGN = "ASSIGN"          # =
    MUL = "MUL"               # *
    DIV = "DIV"               # /
    SUB = "SUB"               # -
    ADD = "ADD"               # +
    GT = "GT"                 # >
    EQ = "EQ"                 # ==
    # Delimiters
    LPAREN = "LPAREN"
    RPAREN = "RPAREN"
    LBRACE = "LBRACE"
    RBRACE = "RBRACE"
    LBRACKET = "LBRACKET"
    RBRACKET = "RBRACKET"
    SEMICOLON = "SEMICOLON"
    COMMA = "COMMA"
    ARROW = "ARROW"           # ->
    # Special
    EOF = "EOF"
    ERROR = "ERROR"


KEYWORDS = {
    "if", "else", "for", "do", "while", "function", "class",
    "inherits", "method", "return", "print",
}

DATATYPES = {"Integer", "Float", "String", "Array", "Stack"}


@dataclass
class Token:
    type: TokenType
    value: str
    line: int
    column: int

    def __repr__(self) -> str:
        return f"Token({self.type.value}, {self.value!r}, {self.line}:{self.column})"


# Order matters: longer/more specific patterns first
_TOKEN_SPEC = [
    ("SKIP", r"[ \t\r\n]+"),
    ("COMMENT", r"//[^\n]*"),
    ("FLOAT", r"\d+\.\d+"),
    ("INT", r"\d+"),
    ("STRING", r'"([^"\\]|\\.)*"'),
    ("ARROW", r"->"),
    ("EQ", r"=="),
    ("ASSIGN", r"="),
    ("MUL", r"\*"),
    ("DIV", r"/"),
    ("ADD", r"\+"),
    ("SUB", r"-"),
    ("GT", r">"),
    ("LPAREN", r"\("),
    ("RPAREN", r"\)"),
    ("LBRACE", r"\{"),
    ("RBRACE", r"\}"),
    ("LBRACKET", r"\["),
    ("RBRACKET", r"\]"),
    ("SEMICOLON", r";"),
    ("COMMA", r","),
    ("IDENT", r"[A-Za-z_][A-Za-z0-9_]*"),
]

_MASTER_RE = re.compile("|".join(f"(?P<{name}>{pat})" for name, pat in _TOKEN_SPEC))


class LexerError(Exception):
    pass


class Lexer:
    def __init__(self, source: str) -> None:
        self.source = source
        self.tokens: List[Token] = []
        self.errors: List[str] = []

    def tokenize(self) -> List[Token]:
        line = 1
        column = 1
        pos = 0
        n = len(self.source)
        while pos < n:
            m = _MASTER_RE.match(self.source, pos)
            if not m:
                ch = self.source[pos]
                self.errors.append(f"Lexical error at {line}:{column}: unexpected character {ch!r}")
                self.tokens.append(Token(TokenType.ERROR, ch, line, column))
                pos += 1
                column += 1
                continue
            kind = m.lastgroup
            value = m.group()
            start_line, start_col = line, column
            # update line/column for consumed text
            newlines = value.count("\n")
            if newlines:
                line += newlines
                column = len(value) - value.rfind("\n")
            else:
                column += len(value)
            pos = m.end()

            if kind == "SKIP" or kind == "COMMENT":
                continue

            if kind == "FLOAT":
                self.tokens.append(Token(TokenType.FLOAT_LITERAL, value, start_line, start_col))
            elif kind == "INT":
                self.tokens.append(Token(TokenType.INTEGER_LITERAL, value, start_line, start_col))
            elif kind == "STRING":
                self.tokens.append(Token(TokenType.STRING_LITERAL, value, start_line, start_col))
            elif kind == "IDENT":
                if value in DATATYPES:
                    self.tokens.append(Token(TokenType.DATATYPE, value, start_line, start_col))
                elif value in KEYWORDS:
                    self.tokens.append(Token(TokenType.KEYWORD, value, start_line, start_col))
                else:
                    self.tokens.append(Token(TokenType.IDENTIFIER, value, start_line, start_col))
            elif kind == "ARROW":
                self.tokens.append(Token(TokenType.ARROW, value, start_line, start_col))
            elif kind == "EQ":
                self.tokens.append(Token(TokenType.EQ, value, start_line, start_col))
            elif kind == "ASSIGN":
                self.tokens.append(Token(TokenType.ASSIGN, value, start_line, start_col))
            elif kind == "MUL":
                self.tokens.append(Token(TokenType.MUL, value, start_line, start_col))
            elif kind == "DIV":
                self.tokens.append(Token(TokenType.DIV, value, start_line, start_col))
            elif kind == "ADD":
                self.tokens.append(Token(TokenType.ADD, value, start_line, start_col))
            elif kind == "SUB":
                self.tokens.append(Token(TokenType.SUB, value, start_line, start_col))
            elif kind == "GT":
                self.tokens.append(Token(TokenType.GT, value, start_line, start_col))
            elif kind == "LPAREN":
                self.tokens.append(Token(TokenType.LPAREN, value, start_line, start_col))
            elif kind == "RPAREN":
                self.tokens.append(Token(TokenType.RPAREN, value, start_line, start_col))
            elif kind == "LBRACE":
                self.tokens.append(Token(TokenType.LBRACE, value, start_line, start_col))
            elif kind == "RBRACE":
                self.tokens.append(Token(TokenType.RBRACE, value, start_line, start_col))
            elif kind == "LBRACKET":
                self.tokens.append(Token(TokenType.LBRACKET, value, start_line, start_col))
            elif kind == "RBRACKET":
                self.tokens.append(Token(TokenType.RBRACKET, value, start_line, start_col))
            elif kind == "SEMICOLON":
                self.tokens.append(Token(TokenType.SEMICOLON, value, start_line, start_col))
            elif kind == "COMMA":
                self.tokens.append(Token(TokenType.COMMA, value, start_line, start_col))
            else:
                self.errors.append(f"Lexical error at {start_line}:{start_col}: unknown token {value!r}")
                self.tokens.append(Token(TokenType.ERROR, value, start_line, start_col))

        self.tokens.append(Token(TokenType.EOF, "", line, column))
        return self.tokens


def lex(source: str) -> (List[Token], List[str]):
    lx = Lexer(source)
    toks = lx.tokenize()
    return toks, lx.errors
