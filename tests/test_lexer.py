import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "src"))

from lexer import lex, TokenType


def test_basic_tokens():
    toks, errs = lex("Integer x = 10;")
    assert errs == []
    types = [t.type for t in toks if t.type != TokenType.EOF]
    assert types == [TokenType.DATATYPE, TokenType.IDENTIFIER, TokenType.ASSIGN, TokenType.INTEGER_LITERAL, TokenType.SEMICOLON]


def test_operators():
    toks, errs = lex("a * b / c - d > e == f")
    assert errs == []
    ops = [t.type for t in toks if t.type != TokenType.EOF]
    assert ops == [TokenType.IDENTIFIER, TokenType.MUL, TokenType.IDENTIFIER, TokenType.DIV,
                   TokenType.IDENTIFIER, TokenType.SUB, TokenType.IDENTIFIER, TokenType.GT,
                   TokenType.IDENTIFIER, TokenType.EQ, TokenType.IDENTIFIER]


def test_string_and_float():
    toks, errs = lex('Float y = 3.14; String s = "hi";')
    assert errs == []
    assert any(t.type == TokenType.FLOAT_LITERAL and t.value == "3.14" for t in toks)
    assert any(t.type == TokenType.STRING_LITERAL and t.value == '"hi"' for t in toks)


def test_keywords():
    toks, errs = lex("if else for do while function class inherits method return print")
    assert errs == []
    assert all(t.type == TokenType.KEYWORD for t in toks if t.type != TokenType.EOF)


def test_lexical_error():
    toks, errs = lex("Integer x = 10 @;")
    assert len(errs) == 1
    assert any(t.type == TokenType.ERROR for t in toks)


def test_comment_skipped():
    toks, errs = lex("Integer x = 1; // comment\nFloat y = 2;")
    assert errs == []
    assert not any("comment" in t.value for t in toks)


if __name__ == "__main__":
    for fn in [test_basic_tokens, test_operators, test_string_and_float,
               test_keywords, test_lexical_error, test_comment_skipped]:
        fn()
    print("All week2 tests passed.")
