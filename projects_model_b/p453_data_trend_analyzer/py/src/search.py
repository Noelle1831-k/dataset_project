"""Predicate filtering, deterministic ranking and top-K selection."""

import domain


ASCENDING = "growth"
METRICS = ("growth", "volatility", "mean")


def signed_div(numerator, denominator):
    """Divide toward zero, independent of language-specific remainder rules."""
    if denominator <= 0:
        return 0
    magnitude = abs(numerator) // denominator
    return magnitude if numerator >= 0 else -magnitude


def metric_value(series, metric):
    """Compute an integer ranking metric, or None when ineligible."""
    count = domain.point_count(series)
    if metric == "growth":
        if count < 2:
            return None
        return series.points[-1][1] - series.points[0][1]
    if metric == "volatility":
        if count < 2:
            return None
        values = domain.values_of(series)
        return max(values) - min(values)
    if metric == "mean":
        if count < 1:
            return None
        total = 0
        for value in domain.values_of(series):
            total += value
        return signed_div(total, count)
    return None


def rank_series(series_list, metric, topk):
    """Return scored series sorted by value descending then id ascending."""
    scored = []
    for series in series_list:
        value = metric_value(series, metric)
        if value is not None:
            scored.append((series, value))
    scored.sort(key=lambda pair: (-pair[1], pair[0].ident))
    if topk > len(scored):
        topk = len(scored)
    return scored[:topk]


def render_rank(ranked, metric):
    """Format a leaderboard with stable one-based positions."""
    lines = ["OK RANK metric={0} n={1}".format(metric, len(ranked))]
    position = 1
    for series, value in ranked:
        lines.append("RANK pos={0} id={1} value={2} points={3}".format(
            position, series.ident, value, len(series.points)))
        position += 1
    return lines


def select_series(series_list, min_points):
    """Filter by observation count with a non-negative guard."""
    selected = []
    floor = min_points if min_points > 0 else 0
    for series in series_list:
        if len(series.points) >= floor:
            selected.append(series)
    return selected
