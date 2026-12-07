"""Read-only range scans, category listings and top-K predicates."""

from parser import valid_cat, parse_uint
import ranking


def list_category(store, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    cat = tokens[1]
    if not valid_cat(cat):
        return ["ERR CAT"]
    rows = store.all_items()
    kept = [exp for exp in rows if exp.cat == cat]
    ordered = ranking.by_amount_then_id(kept)
    lines = ["LIST %s %d" % (cat, len(ordered))]
    for exp in ordered:
        lines.append("%d %d %d" % (exp.eid, exp.amount, exp.day))
    return lines


def top_expenses(store, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    if not tokens[1].isdigit():
        return ["ERR SYNTAX"]
    k = parse_uint(tokens[1], 100)
    if k is None or k < 1:
        return ["ERR ARG"]
    ordered = ranking.by_amount_then_id(store.all_items())
    shown = k if k < len(ordered) else len(ordered)
    lines = ["TOP %d %d" % (k, shown)]
    index = 0
    while index < shown:
        exp = ordered[index]
        lines.append("%d %s %d" % (exp.eid, exp.cat, exp.amount))
        index += 1
    return lines


def category_rows(store, cat):
    """All expenses of a category, amount-descending then id-ascending."""
    kept = []
    for exp in store.all_items():
        if exp.cat == cat:
            kept.append(exp)
    return ranking.by_amount_then_id(kept)
