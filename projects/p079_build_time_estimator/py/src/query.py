"""Predicate scans over live project estimates."""

import analytics
import store as store_mod


def filter_by_limit(store, max_total):
    """Return (id, elapsed) rows satisfying elapsed <= max_total."""
    rows = []
    for item in store_mod.items(store):
        metrics = analytics.metrics(item)
        elapsed = metrics["elapsed"]
        if elapsed <= max_total:
            rows.append((item.id, elapsed))
    return rows


def count_above(store, max_total):
    """Count projects strictly beyond a threshold without materializing rows."""
    total = 0
    for item in store_mod.items(store):
        if analytics.metrics(item)["elapsed"] > max_total:
            total += 1
    return total


def summarize_band(store, low, high):
    """Produce a compact id list for records inside an inclusive band."""
    chosen = []
    for item in store_mod.items(store):
        elapsed = analytics.metrics(item)["elapsed"]
        if elapsed < low:
            continue
        if elapsed > high:
            continue
        chosen.append(item.id)
    return chosen
