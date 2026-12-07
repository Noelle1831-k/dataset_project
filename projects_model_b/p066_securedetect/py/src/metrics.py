"""Integer statistical rollups and canonical report formatting."""


def nearest_rank(sorted_values, percentile):
    """Compute a nearest-rank percentile using integer ceiling arithmetic."""
    count = len(sorted_values)
    if count == 0:
        return 0
    rank = (percentile * count + 99) // 100
    if rank < 1:
        rank = 1
    return sorted_values[rank - 1]


def summarize(values):
    """Return mean/lower-median/p95/max/min for integer scores."""
    if not values:
        return 0, 0, 0, 0, 0
    ordered = sorted(values)
    total = 0
    for value in ordered:
        total += value
    count = len(ordered)
    mean_value = total // count
    median_value = ordered[(count - 1) // 2]
    return mean_value, median_value, nearest_rank(ordered, 95), ordered[-1], ordered[0]


def render_report(registry):
    """Build the unique REPORT line from repository aggregates."""
    total, open_count, mitigated, ignored, alerts = registry.counts()
    scores = [threat.score for threat in registry.records.values()]
    mean_value, median_value, p95, maximum, minimum = summarize(scores)
    return ("REPORT total={} open={} mitigated={} ignored={} alerts={} mean={} median={} "
            "p95={} max={} min={}").format(total, open_count, mitigated, ignored, alerts,
                                           mean_value, median_value, p95, maximum, minimum)
