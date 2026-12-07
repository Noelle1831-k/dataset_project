"""Aggregate statistics over archived runs."""

import query


def empty_stats():
    return {
        "runs": 0,
        "total": 0,
        "mean": 0,
        "median": 0,
        "max": 0,
        "min": 0,
        "top_combo": 0,
        "cars": 0,
        "tracks": 0,
    }


def compute_stats(runs):
    stats = empty_stats()
    count = len(runs)
    if count == 0:
        return stats
    scores = []
    top_combo = 0
    for run in runs:
        scores.append(run["score"])
        if run["max_combo"] > top_combo:
            top_combo = run["max_combo"]
    scores.sort()
    total = query.total_score(runs)
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    stats["runs"] = count
    stats["total"] = total
    stats["mean"] = total // count
    stats["median"] = median
    stats["max"] = scores[-1]
    stats["min"] = scores[0]
    stats["top_combo"] = top_combo
    stats["cars"] = len(query.collect_ids(runs, "car"))
    stats["tracks"] = len(query.collect_ids(runs, "track"))
    return stats


def format_stats(stats):
    return (
        "STATS runs=%d total=%d mean=%d median=%d max=%d min=%d top_combo=%d cars=%d tracks=%d"
        % (
            stats["runs"],
            stats["total"],
            stats["mean"],
            stats["median"],
            stats["max"],
            stats["min"],
            stats["top_combo"],
            stats["cars"],
            stats["tracks"],
        )
    )
