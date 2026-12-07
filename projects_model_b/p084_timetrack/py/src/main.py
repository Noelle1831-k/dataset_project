"""TimeTrack stdin-to-stdout command router."""

import sys

from domain import MAX_LIMIT, MAX_MINUTES, MAX_PERIOD, MAX_ROLLBACK, SORT_FIELDS
from journal import JournalLog
from lexer import (LexError, decode_category, decode_ident, decode_int,
                   parse_options, require_arity, tokenize)
from metrics import compute_report, render_board, render_query, render_report
from ops import OperationEngine
from registry import Registry
from search import query_rows, top_categories


def _query(tokens, registry):
    allowed = {"category", "min", "max", "sort", "order", "limit"}
    options = parse_options(tokens[1:], allowed)
    category = None
    if "category" in options:
        category = decode_category(options["category"])
    low = decode_int(options.get("min", "0"), 0, MAX_PERIOD)
    high = decode_int(options.get("max", str(MAX_PERIOD)), 0, MAX_PERIOD)
    if low > high:
        return ["ERR RANGE"]
    field = options.get("sort", "id")
    if field not in SORT_FIELDS:
        return ["ERR ARG"]
    order = options.get("order", "asc")
    if order not in ("asc", "desc"):
        return ["ERR ARG"]
    limit = decode_int(options.get("limit", str(MAX_LIMIT)), 0, MAX_LIMIT)
    matched, rows = query_rows(registry.entries(), category, low, high,
                               field, order, limit)
    return render_query(matched, rows)


def _report(tokens, registry):
    if len(tokens) > 2:
        return ["ERR SYNTAX"]
    category = None
    if len(tokens) == 2:
        options = parse_options(tokens[1:], {"category"})
        category = decode_category(options["category"])
    entries = registry.entries()
    if category is not None:
        entries = [item for item in entries if item.category == category]
    return [render_report(compute_report(entries))]


def route(tokens, engine, registry):
    """Dispatch one non-empty token sequence; return lines and stop flag."""
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            return ["ERR SYNTAX"], False
        return [], True
    try:
        if command == "ADD":
            require_arity(tokens, 4)
            ident = decode_ident(tokens[1])
            category = decode_category(tokens[2])
            minutes = decode_int(tokens[3], 1, MAX_MINUTES)
            return engine.add(ident, category, minutes), False
        if command == "UPDATE":
            require_arity(tokens, 3)
            ident = decode_ident(tokens[1])
            minutes = decode_int(tokens[2], 1, MAX_MINUTES)
            return engine.update(ident, minutes), False
        if command == "REMOVE":
            require_arity(tokens, 2)
            return engine.remove(decode_ident(tokens[1])), False
        if command == "QUERY":
            return _query(tokens, registry), False
        if command == "REPORT":
            return _report(tokens, registry), False
        if command == "LEADERBOARD":
            require_arity(tokens, 2)
            limit = decode_int(tokens[1], 1, MAX_ROLLBACK)
            groups, chosen = top_categories(registry.entries(), limit)
            return render_board(groups, chosen), False
        if command == "ROLLBACK":
            require_arity(tokens, 2)
            steps = decode_int(tokens[1], 0, MAX_ROLLBACK)
            return engine.rollback(steps), False
        return ["ERR UNKNOWN"], False
    except LexError as error:
        return [error.code], False


def run(stream):
    """Consume line protocol until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        tokens = tokenize(raw.strip())
        if not tokens:
            continue
        lines, stop = route(tokens, engine, registry)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
