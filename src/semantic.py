"""Semantic analyzer for Zara (Week 5)."""

from __future__ import annotations

import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__)))

from lexer import lex, Token, TokenType
from parser import (parse_source, Program, VarDecl, Assign, IfStmt, ForStmt,
                    DoWhileStmt, ReturnStmt, PrintStmt, Block, FunctionDecl,
                    ClassDecl, BinOp, UnaryOp, Literal, Identifier)
from symbol_table import SymbolTable, Symbol, DataType, SymbolKind


class SemanticError(Exception):
    pass


class SemanticAnalyzer:
    def __init__(self):
        self.st = SymbolTable()
        self.errors = []
        self.current_return_type = None
        self.current_class = None

    def error(self, msg):
        self.errors.append(msg)

    def analyze(self, ast):
        self.visit(ast)
        return self.errors

    def visit(self, node):
        method = "visit_" + type(node).__name__
        fn = getattr(self, method, self.generic_visit)
        return fn(node)

    def generic_visit(self, node):
        pass

    def visit_Program(self, node):
        for s in node.statements:
            self.visit(s)

    def visit_VarDecl(self, node):
        dtype = DataType.from_str(node.dtype)
        if node.name in self.st and self.st.search(node.name, self.st.current_scope) is not None:
            self.error(f"Duplicate variable declaration: {node.name}")
        sym = Symbol(node.name, dtype, SymbolKind.VARIABLE, scope=self.st.current_scope)
        self.st.add(sym)
        if node.init is not None:
            init_type = self.visit_expr(node.init)
            if init_type is not None and init_type != dtype:
                self.error(f"Type mismatch in declaration of {node.name}: {dtype.value} vs {init_type.value}")

    def visit_Assign(self, node):
        sym = self.st.search(node.name)
        if sym is None:
            self.error(f"Undeclared variable: {node.name}")
            return None
        rhs = self.visit_expr(node.expr)
        if rhs is not None and rhs != sym.data_type:
            self.error(f"Type mismatch in assignment to {node.name}: {sym.data_type.value} vs {rhs.value}")

    def visit_IfStmt(self, node):
        ct = self.visit_expr(node.cond)
        if ct is not None and ct != DataType.INTEGER and ct != DataType.FLOAT:
            self.error("Condition must be boolean-like (Integer/Float)")
        self.visit(node.then_branch)
        if node.else_branch is not None:
            self.visit(node.else_branch)

    def visit_ForStmt(self, node):
        if node.init is not None:
            self.visit(node.init)
        if node.cond is not None:
            ct = self.visit_expr(node.cond)
            if ct is not None and ct not in (DataType.INTEGER, DataType.FLOAT):
                self.error("For condition must be Integer/Float")
        if node.incr is not None:
            self.visit(node.incr)
        self.visit(node.body)

    def visit_DoWhileStmt(self, node):
        self.visit(node.body)
        ct = self.visit_expr(node.cond)
        if ct is not None and ct not in (DataType.INTEGER, DataType.FLOAT):
            self.error("Do-while condition must be Integer/Float")

    def visit_ReturnStmt(self, node):
        rt = None
        if node.expr is not None:
            rt = self.visit_expr(node.expr)
        if self.current_return_type is not None and rt is not None:
            if rt != self.current_return_type:
                self.error(f"Return type mismatch: expected {self.current_return_type.value}, got {rt.value}")

    def visit_PrintStmt(self, node):
        self.visit_expr(node.expr)

    def visit_Block(self, node):
        for s in node.statements:
            self.visit(s)

    def visit_FunctionDecl(self, node):
        dtype = DataType.from_str(node.ret_type) if node.ret_type != "void" else None
        sym = Symbol(node.name, dtype if dtype else DataType.STRING, SymbolKind.FUNCTION,
                     scope=self.st.current_scope)
        self.st.add(sym)
        self.st.enter_scope(node.name)
        for ptype, pname in node.params:
            pt = DataType.from_str(ptype)
            self.st.add(Symbol(pname, pt, SymbolKind.PARAMETER, scope=node.name))
        prev = self.current_return_type
        self.current_return_type = dtype
        self.visit(node.body)
        self.current_return_type = prev
        self.st.exit_scope()

    def visit_ClassDecl(self, node):
        sym = Symbol(node.name, DataType.STRING, SymbolKind.CLASS, scope=self.st.current_scope,
                     parent_class=node.parent)
        self.st.add(sym)
        self.st.enter_scope(node.name)
        prev = self.current_class
        self.current_class = node.name
        self.visit(node.body)
        self.current_class = prev
        self.st.exit_scope()

    def visit_expr(self, node):
        if isinstance(node, Literal):
            if node.dtype == "Integer":
                return DataType.INTEGER
            if node.dtype == "Float":
                return DataType.FLOAT
            if node.dtype == "String":
                return DataType.STRING
            return None
        if isinstance(node, Identifier):
            sym = self.st.search(node.name)
            if sym is None:
                self.error(f"Undeclared identifier: {node.name}")
                return None
            return sym.data_type
        if isinstance(node, UnaryOp):
            t = self.visit_expr(node.operand)
            return t
        if isinstance(node, BinOp):
            lt = self.visit_expr(node.left)
            rt = self.visit_expr(node.right)
            if node.op in ("*", "/", "-", "+"):
                if lt in (DataType.INTEGER, DataType.FLOAT) and rt in (DataType.INTEGER, DataType.FLOAT):
                    return DataType.FLOAT if (lt == DataType.FLOAT or rt == DataType.FLOAT) else DataType.INTEGER
                self.error(f"Arithmetic operands must be numeric: {lt} {node.op} {rt}")
                return None
            if node.op == ">":
                if lt in (DataType.INTEGER, DataType.FLOAT) and rt in (DataType.INTEGER, DataType.FLOAT):
                    return DataType.INTEGER
                self.error("Comparison operands must be numeric")
                return None
            if node.op == "==":
                return DataType.INTEGER
        return None


def analyze(source: str):
    ast = parse_source(source)
    sa = SemanticAnalyzer()
    errs = sa.analyze(ast)
    return ast, sa, errs
