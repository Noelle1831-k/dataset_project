"""Predicate filtering, range scans, and deterministic top-K ranking."""
from metrics import metric_value, routine_stats


def primary_value(stats, metric):
    """Expose the configured primary metric for range predicates."""
    return metric_value(stats, metric)


def eligible_stats(routines, priority=None, minimum=0, metric="score"):
    """Build stat rows that satisfy optional priority and range predicates."""
    rows = []
    for routine in routines:
        stats = routine_stats(routine)
        if priority is not None and stats["priority"] != priority:
            continue
        if primary_value(stats, metric) < minimum:
            continue
        rows.append(stats)
    return rows


def leaderboard(routines, metric, limit, priority=None, minimum=0):
    """Return the top-K rows ordered by four deterministic keys."""
    rows = eligible_stats(routines, priority, minimum, metric)
    rows.sort(key=lambda stats: (-primary_value(stats, metric), -stats["adherence"],
                                 -stats["priority"], stats["id"]))
    return rows[:limit]
