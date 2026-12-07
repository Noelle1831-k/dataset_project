"""Integer statistical rollups and canonical protocol formatters."""

from domain import floor_div


def calculate(values, target):
    """Compute count, central tendency, spread and outlier statistics."""
    count = len(values)
    if count == 0:
        return {
            "count": 0, "sum": 0, "min": 0, "max": 0, "mean": 0,
            "median": 0, "p25": 0, "p75": 0, "outliers": 0, "match": 0,
        }
    ordered = sorted(values)
    total = sum(ordered)
    mean = floor_div(total, count)
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = floor_div(ordered[count // 2 - 1] + ordered[count // 2], 2)
    p25 = ordered[((count - 1) * 25) // 100]
    p75 = ordered[((count - 1) * 75) // 100]
    iqr = p75 - p25
    low_fence = p25 - 2 * iqr
    high_fence = p75 + 2 * iqr
    outliers = 0
    matched = 0
    for value in ordered:
        if value < low_fence or value > high_fence:
            outliers += 1
        if value == target:
            matched += 1
    return {
        "count": count, "sum": total, "min": ordered[0], "max": ordered[-1],
        "mean": mean, "median": median, "p25": p25, "p75": p75,
        "outliers": outliers, "match": matched,
    }


def format_entry(entry):
    """Render one stable clue line."""
    return f"ENTRY id={entry.ident} value={entry.value}"


def format_filter(count, total, top):
    """Render the FILTER summary line."""
    return f"OK FILTER count={count} sum={total} top={top}"


def format_report(stats, target, passes, revision, alert):
    """Render the REPORT summary in protocol field order."""
    flag = "yes" if alert else "no"
    return (
        f"OK REPORT count={stats['count']} sum={stats['sum']} min={stats['min']} "
        f"max={stats['max']} mean={stats['mean']} median={stats['median']} "
        f"p25={stats['p25']} p75={stats['p75']} outliers={stats['outliers']} "
        f"match={stats['match']} target={target} pass={passes} "
        f"revision={revision} alert={flag}"
    )
