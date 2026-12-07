"""Aggregate statistics and every textual output formatter."""

from domain import classify, efficiency, verdict


def render_row(record):
    """One FILTER result line."""
    return "%d %s eff=%d class=%s time=%d space=%d" % (
        record.rid, record.lang, efficiency(record), classify(record.time),
        record.time, record.space)


def render_rank(position, record, metric, value):
    """One LEADERBOARD result line."""
    return "%d %d %s=%d eff=%d" % (position, record.rid, metric, value,
                                   efficiency(record))


def render_report(record):
    """Full single-record report line with verdict and total units."""
    score = efficiency(record)
    return "REPORT %d lang=%s time=%d space=%d loops=%d depth=%d class=%s eff=%d total=%d verdict=%s" % (
        record.rid, record.lang, record.time, record.space, record.loops,
        record.depth, classify(record.time), score, record.total_units(),
        verdict(score))


def _median(sorted_scores, count):
    """Floor median; the mean of two middles is floor-divided."""
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_scores[middle]
    return (sorted_scores[middle - 1] + sorted_scores[middle]) // 2


def _p90(sorted_scores, count):
    """Nearest-rank 90th percentile over ascending scores."""
    if count == 0:
        return 0
    index = (90 * count + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= count:
        index = count - 1
    return sorted_scores[index]


def compute_stats(records):
    """Mean, median, p90 and outlier count over basis-point scores."""
    scores = sorted(efficiency(rec) for rec in records)
    count = len(scores)
    total = 0
    for score in scores:
        total += score
    outliers = 0
    for score in scores:
        if score < 4_000:
            outliers += 1
    mean = total // count if count else 0
    return {"count": count, "mean": mean, "median": _median(scores, count),
            "p90": _p90(scores, count), "outliers": outliers}


def render_inspect(stats, registry, journal):
    """Global dashboard line."""
    return "INSPECT count=%d mean_eff=%d median_eff=%d p90_eff=%d outliers=%d mutations=%d journal=%d" % (
        stats["count"], stats["mean"], stats["median"], stats["p90"],
        stats["outliers"], registry.mutations, journal.depth())


def render_filter_header(count):
    """Header emitted before FILTER rows."""
    return "FILTER count=%d" % count


def render_board_header(count, metric):
    """Header emitted before LEADERBOARD rows."""
    return "LEADERBOARD count=%d metric=%s" % (count, metric)
