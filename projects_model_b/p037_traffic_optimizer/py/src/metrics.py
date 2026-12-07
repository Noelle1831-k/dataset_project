"""Integer statistical rollups and canonical report formatting."""
from search import render_top


def mean_int(values):
    """Non-negative integer floor mean."""
    return sum(values) // len(values) if values else 0


def median_int(values):
    """Lower-middle integer median for sorted sample values."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_int(values, percent):
    """Nearest-rank integer percentile with percent in 0..100."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


def build_report(registry):
    """Assemble all report fields from repository aggregates."""
    roads = registry.ordered()
    total, opened, closed = registry.counts()
    congestion = [road.congestion_bps() for road in roads]
    minutes = [road.minutes() for road in roads]
    return [f"OK REPORT total={total} open={opened} closed={closed} "
            f"mean_congestion_bps={mean_int(congestion)} "
            f"median_minutes={median_int(minutes)} top={render_top(registry, 3)}"]


def report_metrics(registry):
    """Expose additional deterministic percentile data to callers."""
    values = [road.minutes() for road in registry.ordered()]
    return {"p50": percentile_int(values, 50), "p90": percentile_int(values, 90)}
