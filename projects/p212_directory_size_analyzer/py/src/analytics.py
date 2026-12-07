"""Integer aggregate statistics and canonical report formatting."""


def middle_value(sizes):
    """Median with floor averaging for the even population case."""
    count = len(sizes)
    if count == 0:
        return 0
    if count % 2 == 1:
        return sizes[count // 2]
    left = sizes[count // 2 - 1]
    right = sizes[count // 2]
    total = left + right
    return total // 2


def compute_stats(store):
    """Derive population totals, floor mean, median and outlier count."""
    rows = store.snapshot()
    result = {
        "count": len(rows),
        "total": 0,
        "mean": 0,
        "median": 0,
        "max": 0,
        "min": 0,
        "outliers": 0,
        "maxdepth": 0,
    }
    if len(rows) == 0:
        return result
    sizes = []
    total = 0
    maximum = 0
    minimum = rows[0].size
    maxdepth = 0
    for record in rows:
        total += record.size
        sizes.append(record.size)
        if record.size > maximum:
            maximum = record.size
        if record.size < minimum:
            minimum = record.size
        if record.depth > maxdepth:
            maxdepth = record.depth
    mean = total // len(rows)
    sizes.sort()
    outliers = 0
    limit = mean * 2
    for size in sizes:
        if size > limit:
            outliers += 1
    result["total"] = total
    result["mean"] = mean
    result["median"] = middle_value(sizes)
    result["max"] = maximum
    result["min"] = minimum
    result["outliers"] = outliers
    result["maxdepth"] = maxdepth
    return result


def format_stats(values):
    """One-line STATS report with fixed positional integer fields."""
    return "OK STATS %d %d %d %d %d %d %d %d" % (
        values["count"],
        values["total"],
        values["mean"],
        values["median"],
        values["max"],
        values["min"],
        values["outliers"],
        values["maxdepth"],
    )
