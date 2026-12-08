"""Typed dataset entities and canonical cell conversion rules."""
from dataclasses import dataclass

import lexer

INT = "int"
STR = "str"
BOOL = "bool"
MAX_DATASETS = 64
MAX_COLS = 8
MAX_ROWS = 200


@dataclass(frozen=True)
class Column:
    name: str
    kind: str


class Dataset:
    """A registered table with a format, ordered columns, and canonical rows."""

    def __init__(self, ident, fmt, columns):
        self.ident = ident
        self.fmt = fmt
        self.columns = list(columns)
        self.rows = []

    def column(self, name):
        """Look up a column declaration by its exact name."""
        for col in self.columns:
            if col.name == name:
                return col
        return None

    def joined(self, row):
        """Render a stored row in the protocol's pipe-separated form."""
        return "|".join(row)


def parse_schema(text):
    """Parse and validate a comma-separated `name:type` schema."""
    parts = lexer.split_list(text)
    if not parts or len(parts) > MAX_COLS:
        return None
    columns = []
    seen = set()
    for part in parts:
        fields = part.split(":")
        if len(fields) != 2:
            return None
        name = lexer.parse_name(fields[0], 12)
        kind = lexer.parse_type(fields[1])
        if name is None or kind is None or name in seen:
            return None
        seen.add(name)
        columns.append(Column(name, kind))
    return columns


def canonical_cell(token, kind):
    """Validate one input token and return its canonical stored spelling."""
    if kind == INT:
        value = lexer.parse_int(token)
        return None if value is None else str(value)
    if kind == BOOL:
        return lexer.parse_bool(token)
    if kind == STR:
        return token if lexer.valid_string(token) else None
    return None


def convert_cell(cell, source_kind, target_kind):
    """Coerce a canonical source cell into a target schema type."""
    if source_kind == target_kind:
        return cell
    if target_kind == INT:
        if source_kind == BOOL:
            return "1" if cell == "true" else "0"
        value = lexer.parse_int(cell)
        return None if value is None else str(value)
    if target_kind == BOOL:
        return lexer.parse_bool(cell)
    if target_kind == STR:
        if source_kind == BOOL:
            return cell
        return cell if lexer.valid_string(cell) else None
    return None
