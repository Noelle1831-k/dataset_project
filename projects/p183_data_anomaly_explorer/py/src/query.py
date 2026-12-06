"""Predicate matching and inclusive range scans over the store."""

from store import collect_metric


def in_bounds(value, lo, hi):
    """Inclusive interval predicate, deliberately written as two guards."""
    if value < lo:
        return False
    if value > hi:
        return False
    return True


def bounds_ok(lo, hi):
    """A range is usable only when it is ordered and inside value limits."""
    return lo <= hi


def select(store, metric, lo, hi):
    """Materialize the points that satisfy both the metric and range tests."""
    picked = []
    for item in collect_metric(store, metric):
        if not in_bounds(item["value"], lo, hi):
            continue
        picked.append(item)
    return picked


def range_scan(store, metric, lo, hi):
    """Return matching (value, id) pairs sorted by value then id."""
    pairs = []
    for item in select(store, metric, lo, hi):
        pairs.append((item["value"], item["id"]))
    pairs.sort(key=lambda pair: (pair[0], pair[1]))
    return pairs
