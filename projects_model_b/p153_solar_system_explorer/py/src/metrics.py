"""Integer statistics and canonical output formatting."""

from dataclasses import dataclass


@dataclass
class MetricStats:
    """Aggregate integer summary for one metric column."""

    count: int
    total: int
    mean: int
    median: int
    p90: int
    minimum: int
    maximum: int


def entity_line(entity, children=None, prefix="BODY"):
    """Format an entity in the stable key=value output shape."""
    parts = [
        prefix,
        "id=" + entity.ident,
        "name=" + entity.name,
        "kind=" + entity.kind,
        "parent=" + entity.parent,
        "orbit_km=" + str(entity.orbit_km),
        "radius_km=" + str(entity.radius_km),
        "period_days=" + str(entity.period_days),
    ]
    if children is not None:
        parts.append("children=" + str(children))
    return " ".join(parts)


def compute_stats(values):
    """Compute total, floor mean, lower median, nearest-rank p90, min, max."""
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return MetricStats(0, 0, 0, 0, 0, 0, 0)
    total = sum(ordered)
    mean = total // count
    median = ordered[(count - 1) // 2]
    index = (90 * count + 99) // 100 - 1
    p90 = ordered[max(0, min(index, count - 1))]
    return MetricStats(count, total, mean, median, p90, ordered[0], ordered[-1])


def stats_line(metric, stats):
    """Format a LEADERBOARD population summary with fixed field order."""
    return " ".join([
        "STATS",
        "metric=" + metric,
        "count=" + str(stats.count),
        "total=" + str(stats.total),
        "mean=" + str(stats.mean),
        "median=" + str(stats.median),
        "p90=" + str(stats.p90),
        "min=" + str(stats.minimum),
        "max=" + str(stats.maximum),
    ])
