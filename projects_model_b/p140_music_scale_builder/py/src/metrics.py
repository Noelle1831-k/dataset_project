"""Integer-only statistical rollups and canonical report formatters."""
from domain import scale_span


def percentile(values, percent):
    """Nearest index below a percent rank, using non-negative floor division."""
    if not values:
        return 0
    index = ((len(values) - 1) * percent) // 100
    return values[index]


def summarize(scale):
    """Compute count, range, mean, doubled median, quartiles and outliers."""
    values = sorted(scale.pitches)
    count = len(values)
    if count == 0:
        return {
            "count": 0, "distinct": 0, "min": 0, "max": 0, "span": 0,
            "mean": 0, "median_x2": 0, "p25": 0, "p75": 0, "outliers": 0,
        }
    total = 0
    for value in values:
        total += value
    middle = count // 2
    if count % 2 == 1:
        median_x2 = values[middle] * 2
    else:
        median_x2 = values[middle - 1] + values[middle]
    outliers = 0
    for value in values:
        if abs(value * 2 - median_x2) > 24:
            outliers += 1
    labels = set(scale.pitches[pitch] for pitch in values)
    return {
        "count": count,
        "distinct": len(labels),
        "min": values[0],
        "max": values[-1],
        "span": scale_span(scale),
        "mean": total // count,
        "median_x2": median_x2,
        "p25": percentile(values, 25),
        "p75": percentile(values, 75),
        "outliers": outliers,
    }


def report_line(scale):
    """Render the compact integer report protocol line."""
    stats = summarize(scale)
    return (
        "REPORT id=" + scale.sid
        + " count=" + str(stats["count"])
        + " distinct=" + str(stats["distinct"])
        + " min=" + str(stats["min"])
        + " max=" + str(stats["max"])
        + " span=" + str(stats["span"])
        + " mean=" + str(stats["mean"])
        + " median_x2=" + str(stats["median_x2"])
        + " p25=" + str(stats["p25"])
        + " p75=" + str(stats["p75"])
        + " outliers=" + str(stats["outliers"])
    )


def inspect_line(scale):
    """Render the canonical one-line scale inspection view."""
    pitches = ",".join(str(pitch) for pitch in sorted(scale.pitches))
    return (
        "INSPECT id=" + scale.sid
        + " name=" + scale.name
        + " root=" + str(scale.root)
        + " octaves=" + str(scale.octaves)
        + " count=" + str(len(scale.pitches))
        + " pitches=" + pitches
    )
