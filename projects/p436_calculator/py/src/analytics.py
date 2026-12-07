"""Aggregate statistics over the live variable set, integer only."""

from parser import trunc_div


def median_of(values):
    """Median of an already sorted integer list, truncated toward zero."""
    n = len(values)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return values[mid]
    return trunc_div(values[mid - 1] + values[mid], 2)


def summary(store):
    """Count, sum, min, max, mean and median of every stored value."""
    items = store.items()
    count = len(items)
    if count == 0:
        return {"count": 0, "sum": 0, "min": 0, "max": 0, "mean": 0, "median": 0}
    total = 0
    low = items[0][1]
    high = items[0][1]
    values = []
    for _, value in items:
        total += value
        values.append(value)
        if value < low:
            low = value
        if value > high:
            high = value
    values.sort()
    mean = trunc_div(total, count)
    return {
        "count": count, "sum": total, "min": low, "max": high,
        "mean": mean, "median": median_of(values),
    }


def format_stats(stats):
    """Render the single fixed-width statistics response line."""
    parts = [
        "OK STATS",
        str(stats["count"]),
        str(stats["sum"]),
        str(stats["min"]),
        str(stats["max"]),
        str(stats["mean"]),
        str(stats["median"]),
    ]
    return " ".join(parts)


def spread(stats):
    """Absolute distance between the largest and smallest value."""
    return stats["max"] - stats["min"]
