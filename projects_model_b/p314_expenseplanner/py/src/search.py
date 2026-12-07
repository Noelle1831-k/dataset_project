"""Predicate filtering, stable multi-key ordering, and bounded result sets."""


def _primary(row, sort_key):
    if sort_key == "amount":
        return row.amount
    if sort_key == "day":
        return row.day
    return row.ident


def filter_expenses(registry, period, options):
    """Return canonical output lines for one FILTER request."""
    rows = registry.period_rows(period)
    category = options.get("category")
    low = options.get("min")
    high = options.get("max")
    kept = []
    for row in rows:
        if category is not None and row.category != category:
            continue
        if low is not None and row.amount < low:
            continue
        if high is not None and row.amount > high:
            continue
        kept.append(row)
    if not kept:
        return ["NONE"]
    sort_key = options.get("sort", "id")
    descending = options.get("order", "asc") == "desc"
    ordered = sorted(kept, key=lambda row: row.ident)
    ordered = sorted(ordered, key=lambda row: _primary(row, sort_key), reverse=descending)
    cap = options.get("limit")
    if cap is not None:
        ordered = ordered[:cap]
    return [row.row_line() for row in ordered]
