"""Deterministic multi-key ranking of SKUs by profit, revenue and identifier."""

try:
    from . import parser
except ImportError:
    import parser


def profit_of(sku):
    return sku["revenue"] - sku["cogs"]


def rank(state, k):
    rows = []
    for sku in state.skus.values():
        rows.append(sku)
    rows.sort(key=lambda s: (-profit_of(s), -s["revenue"], s["id"]))
    lines = []
    limit = k
    if limit > len(rows):
        limit = len(rows)
    index = 0
    while index < limit:
        sku = rows[index]
        lines.append(
            "RANK %d %s profit=%d revenue=%d sold=%d"
            % (index + 1, sku["id"], profit_of(sku), sku["revenue"], sku["sold"])
        )
        index += 1
    return lines
