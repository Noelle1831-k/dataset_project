"""Aggregate rollups (mean / median / p90) and report rendering."""

from domain import STATUS_EXPIRED, status_of


def percentile(sorted_values, step):
    """Nearest-rank percentile using a zero-based floor index."""
    if not sorted_values:
        return 0
    index = (len(sorted_values) - 1) * step // 100
    return sorted_values[index]


def median_of(sorted_values):
    """Lower-middle value for odd counts, floor average of the pair for even counts."""
    count = len(sorted_values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def summarize(items, clock):
    """Compute the full REPORT rollup as a plain dictionary."""
    count = len(items)
    if count == 0:
        return None
    values = sorted(item.value for item in items)
    total_qty = 0
    total_value = 0
    expired = 0
    for item in items:
        total_qty += item.qty
        total_value += item.value
        if status_of(item, clock) == STATUS_EXPIRED:
            expired += 1
    return {
        "count": count,
        "qty": total_qty,
        "value": total_value,
        "mean": total_value // count,
        "median": median_of(values),
        "p90": percentile(values, 90),
        "expired": expired,
        "active": count - expired,
    }


def render_report(summary):
    """One canonical REPORT line."""
    return ("OK REPORT count=%d qty=%d value=%d mean=%d median=%d p90=%d "
            "expired=%d active=%d" % (
                summary["count"], summary["qty"], summary["value"],
                summary["mean"], summary["median"], summary["p90"],
                summary["expired"], summary["active"]))
