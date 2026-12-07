"""Statistical rollups and canonical text renderers."""

from domain import MODE_FULL


def _median(values):
    """Lower-middle value for odd counts, floored pairwise mean for even."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _p90(values):
    """Nearest-rank 90th percentile on the ascending size vector."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    if index < 0:
        index = 0
    return ordered[index]


def compute_metrics(items):
    """Aggregate registry contents into the REPORT metric bundle."""
    sizes = [item.size for item in items]
    units = sum(item.effective() for item in items)
    total = sum(sizes)
    count = len(items)
    mean = total // count if count else 0
    median = _median(sizes)
    p90 = _p90(sizes)
    outliers = 0
    if median > 0:
        outliers = sum(1 for size in sizes if size > 2 * median)
    full = sum(1 for item in items if item.mode == MODE_FULL)
    return {
        "count": count,
        "total": total,
        "units": units,
        "mean": mean,
        "median": median,
        "p90": p90,
        "max": max(sizes) if sizes else 0,
        "min": min(sizes) if sizes else 0,
        "outliers": outliers,
        "full": full,
        "incr": count - full,
    }


def render_report(bundle):
    """One-line canonical REPORT payload."""
    return "REPORT %d %d %d %d %d %d %d %d %d %d %d" % (
        bundle["count"], bundle["total"], bundle["units"], bundle["mean"],
        bundle["median"], bundle["p90"], bundle["max"], bundle["min"],
        bundle["outliers"], bundle["full"], bundle["incr"],
    )


def render_rows(rows):
    """Header plus one ROW record per selected archive."""
    lines = ["FILTER %d" % len(rows)]
    for item in rows:
        lines.append("ROW %s %s %s %d %d" % (
            item.ident, item.target, item.mode, item.size, item.ratio))
    return lines
