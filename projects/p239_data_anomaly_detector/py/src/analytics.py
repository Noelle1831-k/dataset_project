"""Aggregates, MAD anomaly scoring and report rendering."""

from parser import VALUE_MIN, VALUE_MAX
from ranking import (median_of, percentile_at, rank_scores, score_of,
                     sort_values, trunc_div)


def sorted_value_list(dataset):
    """All record values in ascending order."""
    return sort_values(dataset.values())


def compute_stats(dataset):
    """Return a fixed tuple of aggregates for the STATS report."""
    values = sorted_value_list(dataset)
    n = len(values)
    if n == 0:
        return (0, 0, 0, 0, 0, 0, 0, 0, 0)
    total = 0
    for value in values:
        total += value
    median = median_of(values)
    deviations = sort_values([abs(value - median) for value in values])
    mad = median_of(deviations)
    mean = trunc_div(total, n)
    p10 = percentile_at(values, 10)
    p90 = percentile_at(values, 90)
    return (n, total, values[0], values[n - 1], mean, median, mad, p10, p90)


def deviation_scores(dataset, alpha):
    """Compute (id, value, score) for every record at or above alpha."""
    values = sorted_value_list(dataset)
    median = median_of(values)
    deviations = sort_values([abs(value - median) for value in values])
    mad = median_of(deviations)
    hits = []
    for ident, value in dataset.pairs():
        deviation = abs(value - median)
        score = score_of(deviation, mad)
        if score >= alpha:
            hits.append((ident, value, score))
    return hits


def detect(dataset, alpha, limit):
    """Rank anomalies and return the printable (found, shown) pair list."""
    hits = deviation_scores(dataset, alpha)
    shown = rank_scores(hits, limit)
    return len(hits), shown


def format_stats(stats):
    """One-line STATS payload with every aggregate in fixed order."""
    text = "STATS"
    for field in stats:
        text += " " + str(field)
    return text


def format_anomaly(found, shown):
    """Header plus one id/value/score line per ranked anomaly."""
    lines = ["ANOM " + str(found) + " " + str(len(shown))]
    for ident, value, score in shown:
        lines.append(ident + " " + str(value) + " " + str(score))
    return lines


def clamp_value(value):
    """Guard used when a caller needs to fold a raw integer into range."""
    if value < VALUE_MIN:
        return VALUE_MIN
    if value > VALUE_MAX:
        return VALUE_MAX
    return value
