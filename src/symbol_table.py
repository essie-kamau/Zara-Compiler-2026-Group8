"""Symbol table for the Zara programming language (Week 1)."""

from __future__ import annotations

from dataclasses import dataclass, field
from enum import Enum
from typing import Any, Dict, List, Optional


class DataType(Enum):
    INTEGER = "Integer"
    FLOAT = "Float"
    STRING = "String"
    ARRAY = "Array"
    STACK = "Stack"

    @classmethod
    def from_str(cls, value: str) -> "DataType":
        for dt in cls:
            if dt.value.lower() == value.lower():
                return dt
        raise ValueError(f"Unknown data type: {value}")


class SymbolKind(Enum):
    VARIABLE = "variable"
    FUNCTION = "function"
    METHOD = "method"
    CLASS = "class"
    PARAMETER = "parameter"


@dataclass
class Symbol:
    name: str
    data_type: DataType
    kind: SymbolKind = SymbolKind.VARIABLE
    scope: str = "global"
    value: Any = None
    params: List["Symbol"] = field(default_factory=list)
    parent_class: Optional[str] = None
    line: int = 0
    column: int = 0

    def __repr__(self) -> str:
        return (f"Symbol(name={self.name!r}, type={self.data_type.value}, "
                f"kind={self.kind.value}, scope={self.scope!r})")


class SymbolTable:
    """Hierarchical symbol table supporting add/update/search/retrieve."""

    def __init__(self) -> None:
        self._scopes: Dict[str, Dict[str, Symbol]] = {"global": {}}
        self._scope_stack: List[str] = ["global"]

    @property
    def current_scope(self) -> str:
        return self._scope_stack[-1]

    def enter_scope(self, scope: str) -> None:
        if scope not in self._scopes:
            self._scopes[scope] = {}
        self._scope_stack.append(scope)

    def exit_scope(self) -> None:
        if len(self._scope_stack) > 1:
            self._scope_stack.pop()

    def add(self, symbol: Symbol) -> bool:
        scope = symbol.scope if symbol.scope else self.current_scope
        if scope not in self._scopes:
            self._scopes[scope] = {}
        bucket = self._scopes[scope]
        if symbol.name in bucket:
            return False  # duplicate in same scope
        symbol.scope = scope
        bucket[symbol.name] = symbol
        return True

    def update(self, name: str, **attrs: Any) -> bool:
        sym = self.search(name)
        if sym is None:
            return False
        for k, v in attrs.items():
            if hasattr(sym, k):
                setattr(sym, k, v)
            else:
                raise AttributeError(f"Symbol has no attribute {k}")
        return True

    def search(self, name: str, scope: Optional[str] = None) -> Optional[Symbol]:
        if scope is not None:
            return self._scopes.get(scope, {}).get(name)
        # search from innermost to outermost
        for sc in reversed(self._scope_stack):
            if name in self._scopes.get(sc, {}):
                return self._scopes[sc][name]
        # fallback global
        return self._scopes.get("global", {}).get(name)

    def retrieve(self, scope: Optional[str] = None) -> List[Symbol]:
        if scope is None:
            out: List[Symbol] = []
            for sc in self._scopes:
                out.extend(self._scopes[sc].values())
            return out
        return list(self._scopes.get(scope, {}).values())

    def delete(self, name: str, scope: Optional[str] = None) -> bool:
        sc = scope if scope is not None else self.current_scope
        bucket = self._scopes.get(sc, {})
        if name in bucket:
            del bucket[name]
            return True
        return False

    def __len__(self) -> int:
        return sum(len(b) for b in self._scopes.values())

    def __contains__(self, name: str) -> bool:
        return self.search(name) is not None

    def display(self) -> str:
        lines = []
        for sc, bucket in self._scopes.items():
            lines.append(f"Scope: {sc}")
            for sym in bucket.values():
                lines.append(f"  {sym}")
        return "\n".join(lines)
