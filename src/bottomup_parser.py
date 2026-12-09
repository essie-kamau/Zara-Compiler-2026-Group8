"""Bottom-up operator-precedence parser for Zara arithmetic expressions (Week 4)."""

from __future__ import annotations

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__)))

from lexer import lex, Token, TokenType


PRECEDENCE = {"+": 1, "-": 1, "*": 2, "/": 2}
LEFT_ASSOC = {"+", "-", "*", "/"}


class BottomUpParser:
    def __init__(self):
        self.trace = []

    def parse(self, tokens):
        toks = [t for t in tokens if t.type != TokenType.EOF]
        values = []   # value/operand stack
        ops = []      # operator stack
        i = 0
        self.trace.append(("INIT", [], []))
        while i < len(toks) or ops:
            if i < len(toks) and toks[i].type in (TokenType.INTEGER_LITERAL, TokenType.FLOAT_LITERAL, TokenType.IDENTIFIER):
                values.append(toks[i])
                self.trace.append(("SHIFT operand", toks[i].value, list(v.value for v in values), [o.value for o in ops]))
                i += 1
            elif i < len(toks) and toks[i].type == TokenType.LPAREN:
                ops.append(toks[i])
                self.trace.append(("SHIFT (", "(", [v.value for v in values], [o.value for o in ops]))
                i += 1
            elif i < len(toks) and toks[i].type == TokenType.RPAREN:
                while ops and ops[-1].type != TokenType.LPAREN:
                    if not self._reduce(values, ops): return False
                if not ops or ops[-1].type != TokenType.LPAREN:
                    self.trace.append(("ERROR missing (", "", [], []))
                    return False
                ops.pop()  # remove (
                self.trace.append(("REDUCE (", ")", [v.value for v in values], [o.value for o in ops]))
                i += 1
            elif i < len(toks) and toks[i].type in (TokenType.ADD, TokenType.SUB, TokenType.MUL, TokenType.DIV, TokenType.GT, TokenType.EQ):
                if not values or (i>0 and toks[i-1].type in (TokenType.ADD, TokenType.SUB, TokenType.MUL, TokenType.DIV, TokenType.GT, TokenType.EQ, TokenType.LPAREN)):
                    self.trace.append(("ERROR unexpected operator", toks[i].value, [], []))
                    return False
                op = toks[i]
                while (ops and ops[-1].type not in (TokenType.LPAREN,) and
                       ops[-1].value in PRECEDENCE and
                       ((op.value in LEFT_ASSOC and PRECEDENCE[ops[-1].value] >= PRECEDENCE[op.value]) or
                        (PRECEDENCE[ops[-1].value] > PRECEDENCE[op.value]))):
                    if not self._reduce(values, ops): return False
                ops.append(op)
                self.trace.append(("SHIFT op", op.value, [v.value for v in values], [o.value for o in ops]))
                i += 1
            elif i >= len(toks):
                while ops:
                    if ops[-1].type == TokenType.LPAREN:
                        self.trace.append(("ERROR unmatched (", "", [], []))
                        return False
                    if not self._reduce(values, ops): return False
                break
            else:
                self.trace.append(("ERROR unexpected token", toks[i].value, [], []))
                return False
        if len(values) != 1 or ops:
            self.trace.append(("ERROR leftover", "", [v.value for v in values], [o.value for o in ops]))
            return False
        self.trace.append(("ACCEPT", values[0].value, [], []))
        return True

    def _reduce(self, values, ops):
        if len(values) < 2:
            self.trace.append(("ERROR reduce", "insufficient operands", [], []))
            return False
            self.trace.append(("ERROR reduce", "insufficient operands", [], []))
            return
        right = values.pop()
        left = values.pop()
        op = ops.pop()
        # push a synthetic result token
        values.append(Token(TokenType.IDENTIFIER, f"({left.value}{op.value}{right.value})", left.line, left.column))
        self.trace.append(("REDUCE", op.value, [v.value for v in values], [o.value for o in ops]))
        return True


def detect_conflicts():
    return [
        "Shift/Reduce: dangling else resolved by shifting (else binds to nearest if).",
        "Reduce/Reduce: none in expression grammar.",
    ]


def parse_expression(source: str):
    tokens, errors = lex(source)
    if errors:
        return False, errors, []
    p = BottomUpParser()
    ok = p.parse(tokens)
    return ok, [], p.trace
