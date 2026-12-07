"""Exact integer aggregate statistics and compact report formatting."""

from parser import metric_name
from store import metric_value


def summarize(store, metric):
    """Compute count, sum, extrema, floor mean, lower median, and threshold hits."""
    values = []
    for athlete in store.all_records():
        values.append(metric_value(athlete, metric))
    count = len(values)
    if count == 0:
        return {
            "metric": metric_name(metric),
            "count": 0,
            "sum": 0,
            "min": 0,
            "max": 0,
            "mean": 0,
            "median": 0,
            "above75": 0,
        }
    total = sum(values)
    ordered = sorted(values)
    above = 0
    for value in values:
        if value > 75:
            above += 1
    return {
        "metric": metric_name(metric),
        "count": count,
        "sum": total,
        "min": ordered[0],
        "max": ordered[-1],
        "mean": total // count,
        "median": ordered[(count - 1) // 2],
        "above75": above,
    }


def format_stats(summary):
    """Render one stable key=value statistics line."""
    return (
        f"STATS metric={summary['metric']} count={summary['count']} "
        f"sum={summary['sum']} min={summary['min']} max={summary['max']} "
        f"mean={summary['mean']} median={summary['median']} "
        f"above75={summary['above75']}"
    )
