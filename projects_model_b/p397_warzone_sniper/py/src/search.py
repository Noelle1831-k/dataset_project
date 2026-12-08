"""Predicate filtering, multi-key ordering and top-K selection."""

import functools

import domain
import lexer
import metrics

DEFAULT_LIMIT = 128
SORT_FIELDS = ("ID", "DISTANCE", "THREAT", "PRIORITY", "SCORE")


def _primary(target, sort_name):
    """Return the configured primary sort value for a target."""
    if sort_name == "DISTANCE":
        return target.distance
    if sort_name == "THREAT":
        return target.threat
    if sort_name == "PRIORITY":
        return target.priority
    if sort_name == "SCORE":
        return target.best
    return target.ident


def _compare(left, right, sort_name, descending):
    """Compare primary keys with an always-ascending identifier tie-break."""
    first = _primary(left, sort_name)
    second = _primary(right, sort_name)
    if first != second:
        result = -1 if first < second else 1
        return -result if descending else result
    if left.ident == right.ident:
        return 0
    return -1 if left.ident < right.ident else 1


def execute(repository, line):
    """Parse FILTER fields, select rows, and return printable lines."""
    lexer.ensure_keys(
        line,
        {"status", "min_threat", "max_distance", "sort", "order", "limit"},
    )
    status_text = lexer.optional_text(line, "status", "ANY", 15).upper()
    if status_text not in ("ANY", "ACTIVE", "ELIMINATED"):
        raise ValueError("BAD_VALUE")
    min_threat = lexer.optional_int(line, "min_threat", 0, 100, 0)
    max_distance = lexer.optional_int(line, "max_distance", 0, 9999, 9999)
    sort_name = lexer.optional_text(line, "sort", "ID", 10).upper()
    order = lexer.optional_text(line, "order", "ASC", 10).upper()
    limit = lexer.optional_int(line, "limit", 1, 128, DEFAULT_LIMIT)
    if sort_name not in SORT_FIELDS or order not in ("ASC", "DESC"):
        raise ValueError("BAD_VALUE")
    selected = []
    for target in repository.items.values():
        if status_text == "ACTIVE" and target.status != domain.ACTIVE:
            continue
        if status_text == "ELIMINATED" and target.status != domain.ELIMINATED:
            continue
        if target.threat < min_threat or target.distance > max_distance:
            continue
        selected.append(target)
    comparator = functools.cmp_to_key(
        lambda left, right: _compare(left, right, sort_name, order == "DESC")
    )
    selected.sort(key=comparator)
    matched = len(selected)
    shown = selected[:limit]
    lines = [metrics.render_target_row("ROW", target) for target in shown]
    lines.append(f"FILTER matched={matched} shown={len(shown)}")
    return lines
