"""Statistical rollups and canonical output formatting."""


def compute_stats(rolls):
    """Compute integer-only summary statistics for active rolls."""
    stats = {
        "count": 0,
        "sum": 0,
        "mean_bp": 0,
        "median": 0,
        "max": 0,
        "perfect": 0,
    }
    if not rolls:
        return stats
    totals = []
    total = 0
    maximum = 0
    perfect = 0
    for roll in rolls:
        totals.append(roll.total)
        total += roll.total
        if roll.total > maximum:
            maximum = roll.total
        if roll.perfect:
            perfect += 1
    totals.sort()
    count = len(totals)
    mean_bp = total * 10000 // count
    median = totals[(count - 1) // 2]
    stats["count"] = count
    stats["sum"] = total
    stats["mean_bp"] = mean_bp
    stats["median"] = median
    stats["max"] = maximum
    stats["perfect"] = perfect
    return stats


def median_of(values):
    """Return the lower integer median of a non-empty copy."""
    ordered = sorted(values)
    if not ordered:
        return 0
    return ordered[(len(ordered) - 1) // 2]


def stats_line(stats):
    """Render the stable STATS one-line protocol record."""
    return "STATS rolls=%d sum=%d mean_bp=%d median=%d max=%d perfect=%d" % (
        stats["count"],
        stats["sum"],
        stats["mean_bp"],
        stats["median"],
        stats["max"],
        stats["perfect"],
    )
