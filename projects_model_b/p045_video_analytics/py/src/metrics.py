"""Integer statistical rollups and canonical output formatters."""

from search import metric_value, outlier_rows


def percentile_index(n, pct):
    """Nearest-rank index used for the median and p90."""
    return (n - 1) * pct // 100


def rollup(values):
    """Compute the fixed integer summary printed by REPORT."""
    n = len(values)
    if n == 0:
        return {"samples": 0, "total": 0, "mean": 0, "median": 0,
                "min": 0, "max": 0, "p90": 0, "outliers": 0}
    ordered = sorted(values)
    total = sum(values)
    return {"samples": n, "total": total, "mean": total // n,
            "median": ordered[percentile_index(n, 50)],
            "min": ordered[0], "max": ordered[-1],
            "p90": ordered[percentile_index(n, 90)], "outliers": 0}


def report_stats(registry, metric, cls):
    """Roll up every feed, then flag strictly-above-twice-mean outliers."""
    values = [metric_value(feed, metric, cls) for feed in registry.ordered()]
    stats = rollup(values)
    rows = outlier_rows(registry, metric, cls, stats["mean"])
    stats["outliers"] = len(rows)
    return stats, rows


def format_filter_header(matched):
    return "FILTER matched=%d" % matched


def format_feed_row(feed, count, dwell, motion):
    return ("FEED cam=%s zone=%s fps=%d conf=%d windows=%d "
            "count=%d dwell=%d motion=%d alerts=%d"
            % (feed.cam, feed.zone, feed.fps, feed.conf, feed.windows,
               count, dwell, motion, feed.alerts))


def format_leaderboard_header(metric, ranked):
    return "LEADERBOARD metric=%s ranked=%d" % (metric, ranked)


def format_rank(pos, cam, value):
    return "RANK pos=%d cam=%s value=%d" % (pos, cam, value)


def format_report(metric, stats):
    if stats["samples"] == 0:
        return "REPORT metric=%s samples=0" % metric
    return ("REPORT metric=%s samples=%d total=%d mean=%d median=%d "
            "min=%d max=%d p90=%d outliers=%d"
            % (metric, stats["samples"], stats["total"], stats["mean"],
               stats["median"], stats["min"], stats["max"], stats["p90"],
               stats["outliers"]))


def format_outlier(cam, value):
    return "OUTLIER cam=%s value=%d" % (cam, value)
