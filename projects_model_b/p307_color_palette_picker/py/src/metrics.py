"""Integer statistical rollups and canonical output formatters."""


def rollup(colors):
    """Compute count, total weight, mean/median luminance, and dominant hue."""
    count = len(colors)
    if count == 0:
        return {
            "count": 0,
            "total": 0,
            "mean": 0,
            "median": 0,
            "dominant": -1,
        }
    total = 0
    lum_sum = 0
    hist = [0] * 16
    for color in colors:
        total += color.weight
        lum_sum += color.lum
        hist[color.bucket] += color.weight
    lums = sorted(color.lum for color in colors)
    mean = lum_sum // count
    median = lums[(count - 1) // 2]
    dominant = 0
    best = -1
    for bucket in range(16):
        if hist[bucket] > best:
            best = hist[bucket]
            dominant = bucket
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "median": median,
        "dominant": dominant,
    }


def render_palette(project_id, colors):
    """Format a PALETTE line; each token carries its complement."""
    body = ",".join(color.triplet() for color in colors) if colors else "-"
    return "PALETTE %s %d %s" % (project_id, len(colors), body)


def render_metrics(summary):
    """Format the METRICS line from a rollup dictionary."""
    return "METRICS %d %d %d %d %d" % (
        summary["count"],
        summary["total"],
        summary["mean"],
        summary["median"],
        summary["dominant"],
    )
