"""Aggregate traffic statistics with integer-only central tendency."""

from query import count_by_status


def compute_stats(segments):
    count = len(segments)
    scores = [item.score for item in segments]
    scores.sort()
    delays = 0
    incidents = 0
    for item in segments:
        delays += item.delay
        incidents += item.incidents
    if count == 0:
        return {
            "n": 0, "avg": 0, "median": 0, "max": 0,
            "delay": 0, "incidents": 0, "counts": count_by_status(segments),
        }
    total = sum(scores)
    avg = total // count
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    return {
        "n": count, "avg": avg, "median": median, "max": scores[-1],
        "delay": delays, "incidents": incidents,
        "counts": count_by_status(segments),
    }


def format_stats(stats):
    counts = stats["counts"]
    return ("STATS %d %d %d %d %d %d %d %d %d %d" %
            (stats["n"], stats["avg"], stats["median"], stats["max"],
             stats["delay"], stats["incidents"], counts["FREE"],
             counts["MODERATE"], counts["HEAVY"], counts["SEVERE"]))
