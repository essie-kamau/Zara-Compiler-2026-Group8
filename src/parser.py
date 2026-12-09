"""Recursive descent parser for Zara (Week 3 - top-down syntax analysis)."""

from __future__ import annotations

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__)))

from lexer import lex, Token, TokenType


class ParseError(Exception):
    def __init__(self, message, token):
        super().__init__(f"{message} at {token.line}:{token.column} (got {token.value!r})")
        self.token = token


class ASTNode:
    pass


class Program(ASTNode):
    def __init__(self, statements):
        self.statements = statements


class VarDecl(ASTNode):
    def __init__(self, dtype, name, init=None):
        self.dtype = dtype; self.name = name; self.init = init


class Assign(ASTNode):
    def __init__(self, name, expr):
        self.name = name; self.expr = expr


class IfStmt(ASTNode):
    def __init__(self, cond, then_branch, else_branch=None):
        self.cond = cond; self.then_branch = then_branch; self.else_branch = else_branch


class ForStmt(ASTNode):
    def __init__(self, init, cond, incr, body):
        self.init = init; self.cond = cond; self.incr = incr; self.body = body


class DoWhileStmt(ASTNode):
    def __init__(self, body, cond):
        self.body = body; self.cond = cond


class ReturnStmt(ASTNode):
    def __init__(self, expr=None):
        self.expr = expr


class PrintStmt(ASTNode):
    def __init__(self, expr):
        self.expr = expr


class Block(ASTNode):
    def __init__(self, statements):
        self.statements = statements


class FunctionDecl(ASTNode):
    def __init__(self, name, params, ret_type, body):
        self.name = name; self.params = params; self.ret_type = ret_type; self.body = body


class ClassDecl(ASTNode):
    def __init__(self, name, parent, body):
        self.name = name; self.parent = parent; self.body = body


class BinOp(ASTNode):
    def __init__(self, op, left, right):
        self.op = op; self.left = left; self.right = right


class UnaryOp(ASTNode):
    def __init__(self, op, operand):
        self.op = op; self.operand = operand


class Literal(ASTNode):
    def __init__(self, value, dtype):
        self.value = value; self.dtype = dtype


class Identifier(ASTNode):
    def __init__(self, name):
        self.name = name


class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0

    def current(self):
        return self.tokens[self.pos]

    def advance(self):
        if self.pos < len(self.tokens) - 1:
            self.pos += 1

    def expect(self, ttype, value=None):
        tok = self.current()
        if tok.type != ttype or (value is not None and tok.value != value):
            raise ParseError(f"Expected {ttype.value} {value or ''}", tok)
        self.advance()
        return tok

    def parse(self):
        stmts = []
        while self.current().type != TokenType.EOF:
            stmts.append(self.parse_top_level())
        return Program(stmts)

    def parse_top_level(self):
        tok = self.current()
        if tok.type == TokenType.KEYWORD and tok.value == "function":
            return self.parse_function()
        if tok.type == TokenType.KEYWORD and tok.value == "class":
            return self.parse_class()
        if tok.type == TokenType.DATATYPE:
            return self.parse_var_decl()
        return self.parse_statement()

    def parse_function(self):
        self.expect(TokenType.KEYWORD, "function")
        name = self.expect(TokenType.IDENTIFIER).value
        self.expect(TokenType.LPAREN)
        params = self.parse_params()
        self.expect(TokenType.RPAREN)
        self.expect(TokenType.ARROW)
        ret = self.expect(TokenType.DATATYPE).value
        body = self.parse_block()
        return FunctionDecl(name, params, ret, body)

    def parse_params(self):
        params = []
        if self.current().type == TokenType.RPAREN:
            return params
        while True:
            dtype = self.expect(TokenType.DATATYPE).value
            name = self.expect(TokenType.IDENTIFIER).value
            params.append((dtype, name))
            if self.current().type == TokenType.COMMA:
                self.advance()
            else:
                break
        return params

    def parse_class(self):
        self.expect(TokenType.KEYWORD, "class")
        name = self.expect(TokenType.IDENTIFIER).value
        parent = None
        if self.current().type == TokenType.KEYWORD and self.current().value == "inherits":
            self.advance()
            parent = self.expect(TokenType.IDENTIFIER).value
        body = self.parse_block()
        return ClassDecl(name, parent, body)

    def parse_var_decl(self):
        dtype = self.expect(TokenType.DATATYPE).value
        name = self.expect(TokenType.IDENTIFIER).value
        init = None
        if self.current().type == TokenType.ASSIGN:
            self.advance()
            init = self.parse_expr()
        self.expect(TokenType.SEMICOLON)
        return VarDecl(dtype, name, init)

    def parse_block(self):
        self.expect(TokenType.LBRACE)
        stmts = []
        while self.current().type != TokenType.RBRACE:
            if self.current().type == TokenType.EOF:
                raise ParseError("Unexpected EOF in block", self.current())
            if self.current().type == TokenType.DATATYPE:
                stmts.append(self.parse_var_decl())
            else:
                stmts.append(self.parse_statement())
        self.expect(TokenType.RBRACE)
        return Block(stmts)

    def parse_statement(self):
        tok = self.current()
        if tok.type == TokenType.KEYWORD:
            if tok.value == "if":
                return self.parse_if()
            if tok.value == "for":
                return self.parse_for()
            if tok.value == "do":
                return self.parse_do_while()
            if tok.value == "return":
                self.advance()
                expr = None
                if self.current().type != TokenType.SEMICOLON:
                    expr = self.parse_expr()
                self.expect(TokenType.SEMICOLON)
                return ReturnStmt(expr)
            if tok.value == "print":
                self.advance()
                self.expect(TokenType.LPAREN)
                e = self.parse_expr()
                self.expect(TokenType.RPAREN)
                self.expect(TokenType.SEMICOLON)
                return PrintStmt(e)
            if tok.value == "method":
                # method declaration inside class treated as statement-ish; parse as function-like
                self.advance()
                name = self.expect(TokenType.IDENTIFIER).value
                self.expect(TokenType.LPAREN)
                params = self.parse_params()
                self.expect(TokenType.RPAREN)
                body = self.parse_block()
                return FunctionDecl(name, params, "void", body)
        if tok.type == TokenType.IDENTIFIER:
            # assignment
            name = tok.value
            self.advance()
            if self.current().type == TokenType.ASSIGN:
                self.advance()
                e = self.parse_expr()
                self.expect(TokenType.SEMICOLON)
                return Assign(name, e)
        if tok.type == TokenType.LBRACE:
            return self.parse_block()
        raise ParseError("Unexpected statement", tok)

    def parse_if(self):
        self.expect(TokenType.KEYWORD, "if")
        self.expect(TokenType.LPAREN)
        cond = self.parse_expr()
        self.expect(TokenType.RPAREN)
        then_b = self.parse_block()
        else_b = None
        if self.current().type == TokenType.KEYWORD and self.current().value == "else":
            self.advance()
            else_b = self.parse_block()
        return IfStmt(cond, then_b, else_b)

    def parse_for(self):
        self.expect(TokenType.KEYWORD, "for")
        self.expect(TokenType.LPAREN)
        init = None
        if self.current().type == TokenType.DATATYPE:
            init = self.parse_var_decl_no_semi()
            self.expect(TokenType.SEMICOLON)
        elif self.current().type == TokenType.IDENTIFIER:
            name = self.current().value
            self.advance()
            self.expect(TokenType.ASSIGN)
            e = self.parse_expr()
            self.expect(TokenType.SEMICOLON)
            init = Assign(name, e)
        else:
            self.expect(TokenType.SEMICOLON)
        cond = None
        if self.current().type != TokenType.SEMICOLON:
            cond = self.parse_expr()
        self.expect(TokenType.SEMICOLON)
        incr = None
        if self.current().type != TokenType.RPAREN:
            if self.current().type == TokenType.IDENTIFIER:
                name = self.current().value
                self.advance()
                self.expect(TokenType.ASSIGN)
                e = self.parse_expr()
                incr = Assign(name, e)
            else:
                incr = self.parse_expr()
        self.expect(TokenType.RPAREN)
        body = self.parse_block()
        return ForStmt(init, cond, incr, body)

    def parse_var_decl_no_semi(self):
        dtype = self.expect(TokenType.DATATYPE).value
        name = self.expect(TokenType.IDENTIFIER).value
        init = None
        if self.current().type == TokenType.ASSIGN:
            self.advance()
            init = self.parse_expr()
        return VarDecl(dtype, name, init)

    def parse_do_while(self):
        self.expect(TokenType.KEYWORD, "do")
        body = self.parse_block()
        self.expect(TokenType.KEYWORD, "while")
        self.expect(TokenType.LPAREN)
        cond = self.parse_expr()
        self.expect(TokenType.RPAREN)
        self.expect(TokenType.SEMICOLON)
        return DoWhileStmt(body, cond)

    # ---- expressions ----
    def parse_expr(self):
        return self.parse_equality()

    def parse_equality(self):
        left = self.parse_relational()
        while self.current().type == TokenType.EQ:
            self.advance()
            right = self.parse_relational()
            left = BinOp("==", left, right)
        return left

    def parse_relational(self):
        left = self.parse_additive()
        while self.current().type == TokenType.GT:
            self.advance()
            right = self.parse_additive()
            left = BinOp(">", left, right)
        return left

    def parse_additive(self):
        left = self.parse_multiplicative()
        while self.current().type in (TokenType.ADD, TokenType.SUB):
            op = self.current().value
            self.advance()
            right = self.parse_multiplicative()
            left = BinOp(op, left, right)
        return left

    def parse_multiplicative(self):
        left = self.parse_primary()
        while self.current().type in (TokenType.MUL, TokenType.DIV):
            op = self.current().value
            self.advance()
            right = self.parse_primary()
            left = BinOp(op, left, right)
        return left

    def parse_primary(self):
        tok = self.current()
        if tok.type == TokenType.INTEGER_LITERAL:
            self.advance()
            return Literal(tok.value, "Integer")
        if tok.type == TokenType.FLOAT_LITERAL:
            self.advance()
            return Literal(tok.value, "Float")
        if tok.type == TokenType.STRING_LITERAL:
            self.advance()
            return Literal(tok.value, "String")
        if tok.type == TokenType.IDENTIFIER:
            self.advance()
            return Identifier(tok.value)
        if tok.type == TokenType.LPAREN:
            self.advance()
            e = self.parse_expr()
            self.expect(TokenType.RPAREN)
            return e
        if tok.type == TokenType.SUB:
            self.advance()
            return UnaryOp("-", self.parse_primary())
        raise ParseError("Expected expression", tok)


def parse_source(source: str):
    tokens, errors = lex(source)
    if errors:
        raise ParseError("Lexical errors: " + "; ".join(errors), tokens[0])
    p = Parser(tokens)
    return p.parse()
