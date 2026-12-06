"""Deterministic multi-key ranking and robust anomaly detection."""

from analytics import describe, deviation, score_bp
from store import collect_metric


def rank_top(store, metric, k):
    """Rank by anomaly score desc, deviation desc, then id ascending."""
    stats = describe(store, metric)
    rows = []
    for item in collect_metric(store, metric):
        dev = deviation(item["value"], stats["mean"])
        score = score_bp(dev, stats["scale"])
        rows.append((score, dev, item["id"], item["value"]))
    rows.sort(key=lambda row: (-row[0], -row[1], row[2]))
    return rows[:k]


def scan_anomalies(store, metric, bp, k):
    """Flag points whose score reaches the basis-point threshold."""
    stats = describe(store, metric)
    flagged = []
    total = 0
    for item in collect_metric(store, metric):
        dev = deviation(item["value"], stats["mean"])
        score = score_bp(dev, stats["scale"])
        if score >= bp:
            flagged.append((score, dev, item["id"], item["value"]))
            total += 1
    flagged.sort(key=lambda row: (-row[0], -row[1], row[2]))
    return total, flagged[:k]
