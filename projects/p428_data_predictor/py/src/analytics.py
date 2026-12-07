"""Integer aggregate statistics for the active dataset."""


def floor_divide(total, count):
    """Mathematical floor division for a positive denominator."""
    return total // count


def sorted_targets(rows):
    """Return target values in nondecreasing order."""
    values = []
    for row in rows:
        values.append(row.y)
    values.sort()
    return values


def stats_snapshot(store):
    """Compute count, floored means, median, and target extrema."""
    rows = store.all_rows()
    count = len(rows)
    if count == 0:
        return {"count": 0}
    sum_x1 = 0
    sum_x2 = 0
    sum_y = 0
    for row in rows:
        sum_x1 += row.x1
        sum_x2 += row.x2
        sum_y += row.y
    targets = sorted_targets(rows)
    middle = (count - 1) // 2
    result = {
        "count": count,
        "mean_x1": floor_divide(sum_x1, count),
        "mean_x2": floor_divide(sum_x2, count),
        "mean_y": floor_divide(sum_y, count),
        "median_y": targets[middle],
        "min_y": targets[0],
        "max_y": targets[count - 1],
    }
    return result


def stats_reply(store):
    """Render the one-line statistics response."""
    snap = stats_snapshot(store)
    if snap["count"] == 0:
        return "OK count=0"
    return ("OK count=%d mean_x1=%d mean_x2=%d mean_y=%d "
            "median_y=%d min_y=%d max_y=%d") % (
                snap["count"], snap["mean_x1"], snap["mean_x2"],
                snap["mean_y"], snap["median_y"], snap["min_y"],
                snap["max_y"])
