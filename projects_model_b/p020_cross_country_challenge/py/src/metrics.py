"""Integer statistical rollups (mean, median, percentiles, outliers)."""


def mean(values):
    """Floor-average of a non-empty integer sample."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Middle value, averaging the two central samples for even sizes."""
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Nearest-rank percentile with an integer-only rank computation."""
    ordered = sorted(values)
    size = len(ordered)
    rank = (percent * size + 99) // 100
    if rank < 1:
        rank = 1
    if rank > size:
        rank = size
    return ordered[rank - 1]


def outlier_count(values, avg):
    """Count samples exceeding 150% of the mean without any float math."""
    flagged = 0
    for value in values:
        if value * 100 > avg * 150:
            flagged += 1
    return flagged


def summarize(results):
    """Build the REPORT payload; returns None for an empty result table."""
    if not results:
        return None
    times = [record["time"] for record in results]
    avg = mean(times)
    return {
        "results": len(times),
        "mean": avg,
        "median": median(times),
        "p90": percentile(times, 90),
        "p10": percentile(times, 10),
        "spread": percentile(times, 90) - percentile(times, 10),
        "outliers": outlier_count(times, avg),
    }


def render_stats(summary, rig_count):
    """Format the aggregate STATS line."""
    return ("STATS rigs=%d results=%d mean=%d median=%d p90=%d spread=%d outliers=%d"
            % (rig_count, summary["results"], summary["mean"], summary["median"],
               summary["p90"], summary["spread"], summary["outliers"]))
