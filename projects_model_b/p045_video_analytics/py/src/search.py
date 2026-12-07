"""Predicate filtering, range scans, multi-key sorting and top-K ranking."""

METRICS = ("count", "dwell", "motion")


def metric_value(feed, metric, cls):
    """Scoped count/dwell/motion value for a feed."""
    totals = feed.totals_for(cls)
    return totals[METRICS.index(metric)]


def filter_feeds(registry, zone=None, cls=None, min_dwell=None, max_conf=None):
    """Scan feeds by optional zone, class, dwell floor and threshold ceiling."""
    rows = []
    for feed in registry.ordered():
        if zone is not None and feed.zone != zone:
            continue
        if max_conf is not None and feed.conf > max_conf:
            continue
        count, dwell, motion = feed.totals_for(cls)
        if min_dwell is not None and dwell < min_dwell:
            continue
        rows.append((feed, count, dwell, motion))
    return rows


def leaderboard(registry, metric, k, zone=None, cls=None):
    """Rank feeds by descending metric, breaking ties on ascending id."""
    rows = []
    for feed in registry.ordered():
        if zone is not None and feed.zone != zone:
            continue
        value = metric_value(feed, metric, cls)
        if value <= 0:
            continue
        rows.append((feed.cam, value))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows[:k]


def outlier_rows(registry, metric, cls, mean):
    """Feeds strictly above twice the mean, ordered by value then id."""
    rows = []
    if mean <= 0:
        return rows
    limit = 2 * mean
    for feed in registry.ordered():
        value = metric_value(feed, metric, cls)
        if value > limit:
            rows.append((feed.cam, value))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows
