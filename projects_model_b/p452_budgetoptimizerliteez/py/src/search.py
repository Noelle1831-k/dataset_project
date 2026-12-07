"""Predicate filtering, stable multi-key ordering and top-K selection."""
from domain import classify, format_row
from lexer import LexError, parse_args, parse_category, parse_uint

SORTS = {"id", "usage", "limit", "spent"}
STATES = {"UNDER", "NEAR", "OVER"}


def parse_filter(tokens):
    """Validate FILTER arguments and return a typed options dictionary."""
    args = parse_args(
        tokens,
        {"cat", "status", "min_usage", "max_usage", "sort", "order", "top"},
    )
    options = {
        "cat": parse_category(args["cat"]) if "cat" in args else None,
        "status": args.get("status", "").upper() or None,
        "min": parse_uint(args["min_usage"], 1000000) if "min_usage" in args else None,
        "max": parse_uint(args["max_usage"], 1000000) if "max_usage" in args else None,
        "sort": args.get("sort", "id"),
        "order": args.get("order", "asc"),
        "top": parse_uint(args["top"], 1000) if "top" in args else None,
    }
    if options["status"] not in STATES and options["status"] is not None:
        raise LexError("ARG")
    if options["sort"] not in SORTS or options["order"] not in {"asc", "desc"}:
        raise LexError("ARG")
    if options["min"] is not None and options["max"] is not None:
        if options["min"] > options["max"]:
            raise LexError("ARG")
    if options["top"] is not None and options["top"] <= 0:
        raise LexError("ARG")
    return options


def sort_rows(rows, sort_key, order):
    """Sort by a primary key, using ascending id as the stable tie-break."""
    if sort_key == "id":
        rows.sort(key=lambda item: item.id, reverse=(order == "desc"))
        return rows
    accessor = {
        "usage": lambda item: (item.spent * 10000) // item.limit,
        "limit": lambda item: item.limit,
        "spent": lambda item: item.spent,
    }[sort_key]
    rows.sort(key=lambda item: item.id)
    rows.sort(key=accessor, reverse=(order == "desc"))
    return rows


def filter_budgets(repo, tokens):
    """Apply all predicates, order survivors and emit a bounded result page."""
    opts = parse_filter(tokens)
    rows = []
    for budget in repo.active():
        bp, state = classify(budget)
        if opts["cat"] is not None and budget.category != opts["cat"]:
            continue
        if opts["status"] is not None and state != opts["status"]:
            continue
        if opts["min"] is not None and bp < opts["min"]:
            continue
        if opts["max"] is not None and bp > opts["max"]:
            continue
        rows.append(budget)
    matched = len(rows)
    sort_rows(rows, opts["sort"], opts["order"])
    if opts["top"] is not None:
        rows = rows[: opts["top"]]
    lines = [f"OK FILTER count={matched} shown={len(rows)}"]
    lines.extend(format_row(budget) for budget in rows)
    return True, lines
