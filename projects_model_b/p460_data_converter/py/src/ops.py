"""Stateful converter operations with atomic validation and journal hooks."""
import domain
import lexer


class OperationEngine:
    """Mutation service that keeps registry and undo journal consistent."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def define(self, ident_text, format_text, schema_text):
        """Create an empty dataset after validating its complete schema."""
        ident = lexer.parse_ident(ident_text)
        fmt = lexer.parse_format(format_text)
        columns = domain.parse_schema(schema_text)
        if ident is None or fmt is None or columns is None:
            return "ERR SYNTAX", []
        if self.registry.get(ident) is not None:
            return "ERR EXISTS", []
        dataset = domain.Dataset(ident, fmt, columns)
        if not self.registry.add(dataset):
            return "ERR LIMIT", []
        self.journal.record("create", ident)
        return "OK DEFINE id=%s format=%s cols=%d" % (ident, fmt, len(columns)), []

    def append(self, ident_text, values_text):
        """Append one row only when every cell matches the target schema."""
        ident = lexer.parse_ident(ident_text)
        dataset = self.registry.get(ident) if ident is not None else None
        if dataset is None:
            return "ERR NOT_FOUND", []
        if len(dataset.rows) >= domain.MAX_ROWS:
            return "ERR LIMIT", []
        tokens = values_text.split("|")
        if len(tokens) != len(dataset.columns):
            return "ERR ARG", []
        row = []
        for token, col in zip(tokens, dataset.columns):
            cell = domain.canonical_cell(token, col.kind)
            if cell is None:
                return "ERR TYPE", []
            row.append(cell)
        dataset.rows.append(tuple(row))
        self.journal.record("append", ident)
        return "OK APPEND id=%s rows=%d" % (ident, len(dataset.rows)), []

    def convert(self, source_text, new_text, format_text, specs_text):
        """Project columns and coerce types into a fresh atomic dataset."""
        source_id = lexer.parse_ident(source_text)
        new_id = lexer.parse_ident(new_text)
        fmt = lexer.parse_format(format_text)
        source = self.registry.get(source_id) if source_id is not None else None
        if source is None:
            return "ERR NOT_FOUND", []
        if fmt is None or new_id is None or self.registry.get(new_id) is not None:
            return "ERR EXISTS" if self.registry.get(new_id) is not None else "ERR SYNTAX", []
        projections = []
        seen = set()
        for part in lexer.split_list(specs_text):
            fields = part.split(":")
            if len(fields) != 2:
                return "ERR SYNTAX", []
            col = source.column(fields[0])
            kind = lexer.parse_type(fields[1])
            if col is None:
                return "ERR NOT_FOUND", []
            if kind is None or col.name in seen:
                return "ERR TYPE" if kind is None else "ERR ARG", []
            seen.add(col.name)
            projections.append((col, kind))
        if not projections or len(projections) > domain.MAX_COLS:
            return "ERR ARG", []
        target = domain.Dataset(new_id, fmt, [domain.Column(c.name, k) for c, k in projections])
        for row in source.rows:
            converted = []
            for (col, kind) in projections:
                cell = domain.convert_cell(row[source.columns.index(col)], col.kind, kind)
                if cell is None:
                    return "ERR TYPE", []
                converted.append(cell)
            target.rows.append(tuple(converted))
        if not self.registry.add(target):
            return "ERR LIMIT", []
        self.journal.record("create", new_id)
        line = "OK CONVERT id=%s source=%s format=%s rows=%d cols=%d"
        return line % (new_id, source_id, fmt, len(target.rows), len(projections)), []
