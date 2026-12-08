"""Integer statistical rollups and canonical output formatters."""
import domain


def mean_value(values):
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest-rank p90: sorted index ceil(0.9*n)-1, computed in integers."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) * 9 + 9) // 10 - 1
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def summarize(values):
    ordered = sorted(values)
    return {
        "mean": mean_value(ordered),
        "median": median_value(ordered),
        "p90": percentile90(ordered),
        "min": ordered[0] if ordered else 0,
        "max": ordered[-1] if ordered else 0,
    }


def report_lines(registry):
    """Format registry counts and score statistics as two protocol lines."""
    counts = registry.status_counts()
    stats = summarize(registry.all_scores())
    return [
        "REPORT total={} open={} triaged={} resolved={} suppressed={} alerts={}".format(
            len(registry), counts[domain.STATUS_OPEN],
            counts[domain.STATUS_TRIAGED], counts[domain.STATUS_RESOLVED],
            counts[domain.STATUS_SUPPRESSED], registry.alert_count),
        "SCORE mean={mean} median={median} p90={p90} min={min} max={max}".format(
            **stats),
    ]


def finding_row(finding):
    return ("ROW id={} asset={} category={} severity={} confidence={} "
            "score={} status={} alert={}").format(
                finding.ident, finding.asset, finding.category,
                finding.severity, finding.confidence, finding.score,
                finding.status, finding.alert)
