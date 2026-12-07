"""Integer-only rollups and canonical report formatting."""

from search import top_value_ids


def lower_median(values):
    """Return the lower median without floating-point arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def report_counters(registry):
    """Build a deterministic dictionary of list statistics."""
    rows = registry.rows()
    total_qty, spend, value = registry.counters()
    count = len(rows)
    if count == 0:
        return count, total_qty, spend, value, 0, 0, "-"
    priority_sum = sum(item.priority for item in rows)
    average = priority_sum // count
    median = lower_median([item.priority for item in rows])
    top = ",".join(top_value_ids(rows, 3)) if rows else "-"
    return count, total_qty, spend, value, average, median, top


def report_lines(registry):
    """Render the REPORT command as one canonical output line."""
    count, qty, spend, value, average, median, top = report_counters(registry)
    return [
        "REPORT items={} qty={} spend={} value={} avgp={} medp={} top={}".format(
            count, qty, spend, value, average, median, top
        )
    ]
