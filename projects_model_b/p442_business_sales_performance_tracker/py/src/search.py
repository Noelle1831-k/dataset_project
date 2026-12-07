"""Predicate filtering and deterministic multi-key sales ranking."""
from domain import ANY, CLOSED


def filter_sales(registry, region, status, low, high):
    """Filter records and return them ordered canonically by id."""
    chosen = []
    for sale in registry.records.values():
        if region != ANY and sale.region != region:
            continue
        if status != ANY and sale.status != status:
            continue
        if sale.amount < low or sale.amount > high:
            continue
        chosen.append(sale)
    return sorted(chosen, key=lambda sale: sale.ident)


def leaderboard_rows(registry, limit):
    """Aggregate closed revenue per rep; sort revenue desc, then rep asc."""
    totals = {}
    for sale in registry.records.values():
        if sale.status != CLOSED:
            continue
        revenue, deals = totals.get(sale.rep, (0, 0))
        totals[sale.rep] = (revenue + sale.amount, deals + 1)
    ordered = sorted(totals.items(), key=lambda item: (-item[1][0], item[0]))
    return [(rep, values[0], values[1]) for rep, values in ordered[:limit]]
