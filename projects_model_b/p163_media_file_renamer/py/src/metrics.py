"""Integer statistical rollups and canonical report formatting."""


def summarize(values):
    """Compute floor mean, median, nearest-rank p90 and extremes."""
    if not values:
        return None
    ordered = sorted(values)
    count = len(ordered)
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    rank = (90 * count + 99) // 100
    p90 = ordered[max(0, rank - 1)]
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "median": median,
        "min": ordered[0],
        "max": ordered[-1],
        "p90": p90,
    }


def group_values(records, by):
    """Bucket byte sizes by kind or folder, returning ordered keys."""
    buckets = {}
    for record in records:
        key = record.kind if by == "kind" else record.folder
        if key not in buckets:
            buckets[key] = []
        buckets[key].append(record.size)
    return buckets


def format_group(key, values):
    """Format one fully materialized group summary."""
    stats = summarize(values)
    return ("GROUP key=%s count=%d total=%d mean=%d median=%d "
            "min=%d max=%d p90=%d" %
            (key, stats["count"], stats["total"], stats["mean"],
             stats["median"], stats["min"], stats["max"], stats["p90"]))
