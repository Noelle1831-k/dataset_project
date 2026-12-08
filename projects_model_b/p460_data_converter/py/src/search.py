"""Predicate scans and deterministic top-k ranking."""
import domain
import lexer

OPS = ("eq", "ne", "lt", "le", "gt", "ge")


def _decode_predicate(column, op, text):
    if op not in OPS:
        return "ERR ARG", None
    if column.kind == domain.INT:
        value = lexer.parse_int(text)
        return ("ERR TYPE", None) if value is None else ("OK", value)
    if op not in ("eq", "ne"):
        return "ERR ARG", None
    if column.kind == domain.BOOL:
        value = lexer.parse_bool(text)
        return ("ERR TYPE", None) if value is None else ("OK", value)
    return ("OK", text) if lexer.valid_string(text) else ("ERR TYPE", None)


def _matches(cell, kind, op, wanted):
    if kind == domain.INT:
        left, right = int(cell), int(wanted)
        if op == "eq":
            return left == right
        if op == "ne":
            return left != right
        if op == "lt":
            return left < right
        if op == "le":
            return left <= right
        if op == "gt":
            return left > right
        return left >= right
    return cell == wanted if op == "eq" else cell != wanted


def filter_rows(registry, ident, column_name, op, text):
    """Scan a dataset and render matching rows in index order."""
    dataset = registry.get(ident)
    if dataset is None:
        return "ERR NOT_FOUND", []
    column = dataset.column(column_name)
    if column is None:
        return "ERR NOT_FOUND", []
    code, wanted = _decode_predicate(column, op, text)
    if code != "OK":
        return code, []
    index = dataset.columns.index(column)
    lines = []
    for row_number, row in enumerate(dataset.rows):
        if _matches(row[index], column.kind, op, wanted):
            lines.append("ROW row=%d data=%s" % (row_number, dataset.joined(row)))
    summary = "OK FILTER id=%s col=%s matched=%d" % (ident, column_name, len(lines))
    return summary, lines


def rank_rows(registry, ident, column_name, k_text):
    """Return the top-k integer rows using value then index tie-breaking."""
    dataset = registry.get(ident)
    if dataset is None:
        return "ERR NOT_FOUND", []
    column = dataset.column(column_name)
    k = lexer.parse_int(k_text, 1, 1000)
    if column is None:
        return "ERR NOT_FOUND", []
    if column.kind != domain.INT:
        return "ERR TYPE", []
    if k is None:
        return "ERR ARG", []
    if not dataset.rows:
        return "ERR EMPTY", []
    index = dataset.columns.index(column)
    ordered = sorted(enumerate(dataset.rows), key=lambda item: (-int(item[1][index]), item[0]))
    lines = []
    for pos, (row_number, row) in enumerate(ordered[:k], 1):
        lines.append("RANK pos=%d row=%d value=%s" % (pos, row_number, row[index]))
    summary = "OK RANK id=%s col=%s shown=%d" % (ident, column_name, len(lines))
    return summary, lines
