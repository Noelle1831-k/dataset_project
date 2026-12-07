"""Aggregate coverage statistics with exact non-negative integer arithmetic."""

from store import count_value, row_counts


def coverage_bp(foreground, total):
    """Coverage in basis points, floored."""
    if total <= 0:
        return 0
    return (foreground * 10000) // total


def mean_row_milli(foreground, rows):
    """Foreground pixels per row in thousandths, floored."""
    if rows <= 0:
        return 0
    return (foreground * 1000) // rows


def median_of(values):
    """Integer median; even sizes take the floored mean of the middle pair."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def stats_line(canvas):
    total = canvas.area()
    foreground = count_value(canvas, 1)
    background = total - foreground
    rows = row_counts(canvas)
    parts = [
        "STATS",
        str(foreground),
        str(background),
        str(total),
        str(coverage_bp(foreground, total)),
        str(mean_row_milli(foreground, len(rows))),
        str(median_of(rows)),
    ]
    return " ".join(parts)
