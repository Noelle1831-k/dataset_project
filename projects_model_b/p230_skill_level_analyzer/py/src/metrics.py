"""Integer-only statistical rollups and canonical report formatting."""

from domain import OUTLIER_MARGIN

EMPTY_STATS = {
    "mean": 0, "median": 0, "p90": 0, "max": 0, "min": 0, "outliers": 0,
}


def calculate_stats(scores):
    """Compute floor mean, lower median, p90 rank, extrema, and outliers."""
    if not scores:
        return dict(EMPTY_STATS)
    ordered = sorted(scores)
    total = 0
    for score in ordered:
        total += score
    count = len(ordered)
    mean = total // count
    median = ordered[(count - 1) // 2]
    p90_rank = (90 * count + 99) // 100
    p90 = ordered[p90_rank - 1]
    outliers = 0
    for score in ordered:
        deviation = score - mean
        if deviation < 0:
            deviation = -deviation
        if deviation > OUTLIER_MARGIN:
            outliers += 1
    return {
        "mean": mean,
        "median": median,
        "p90": p90,
        "max": ordered[-1],
        "min": ordered[0],
        "outliers": outliers,
    }


def report(registry):
    """Build the two-line summary from current registry contents."""
    items = registry.all_items()
    scores = []
    for item in items:
        scores.append(item.score())
    bands = registry.status_counts()
    stats = calculate_stats(scores)
    summary = (
        f"SUMMARY skills={len(items)} ready={bands['READY']} "
        f"training={bands['TRAINING']} blocked={bands['BLOCKED']}"
    )
    detail = (
        f"STATS mean={stats['mean']} median={stats['median']} "
        f"p90={stats['p90']} max={stats['max']} min={stats['min']} "
        f"outliers={stats['outliers']}"
    )
    return [summary, detail]
