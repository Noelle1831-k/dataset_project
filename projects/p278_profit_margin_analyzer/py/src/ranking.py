"""Deterministic multi-key ordering for margin leaderboards."""

from query import select_products


def order_products(store, category=None):
    items = select_products(store, category)
    items.sort(key=lambda item: (-item.margin(), -item.profit(), item.pid))
    return items


def rank_products(store, category, limit):
    ordered = order_products(store, category)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def rank_lines(store, category, limit):
    selected = rank_products(store, category, limit)
    lines = ["OK RANK " + str(len(selected))]
    position = 0
    for item in selected:
        position += 1
        lines.append("RANK " + " ".join([
            str(position),
            item.pid,
            str(item.margin()),
            str(item.profit()),
        ]))
    return lines
