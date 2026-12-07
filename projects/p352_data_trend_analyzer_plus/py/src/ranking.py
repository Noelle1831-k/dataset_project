"""Deterministic slope ranking with id tie-breaking."""

from analytics import compute_trend
from store import list_series


def sort_rows(rows):
    return sorted(rows, key=lambda row: (-row["slope"], row["id"]))


def rank_series(store, limit):
    rows = []
    for series in list_series(store):
        trend = compute_trend(series)
        if trend is None:
            continue
        rows.append({"id": series["id"], "slope": trend["slope"]})
    rows = sort_rows(rows)
    if limit > len(rows):
        limit = len(rows)
    return rows[:limit]


def best_series(store):
    ranked = rank_series(store, 1)
    if len(ranked) == 0:
        return None
    return ranked[0]["id"]
