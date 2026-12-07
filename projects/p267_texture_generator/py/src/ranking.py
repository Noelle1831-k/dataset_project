"""Deterministic multi-key ranking of layers (sum desc, max desc, id asc)."""

from analytics import ok_line
from store import distinct_count, totals


def ranking_rows(store):
    """Collect comparable rows for every live layer."""
    rows = []
    for lid in store.ids():
        layer = store.get(lid)
        low, high, total = totals(layer)
        rows.append((total, high, low, lid, distinct_count(layer)))
    return rows


def rank_rows(rows, limit):
    """Stable three-key comparison implemented without locale-sensitive sorting."""
    ordered = sorted(rows, key=lambda row: (-row[0], -row[1], row[3]))
    take = limit
    if take > len(ordered):
        take = len(ordered)
    return ordered[:take], take


def rank_line(store, limit):
    rows = ranking_rows(store)
    chosen, take = rank_rows(rows, limit)
    parts = [take]
    for total, high, low, lid, distinct in chosen:
        parts.extend([lid, total, high, distinct])
    return ok_line("RANK", parts)
