"""Aggregate score statistics with integer-only central tendency."""

from ranking import ranked_clips, score_of


def median_scores(sorted_values):
    size = len(sorted_values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def build_stats(store):
    clips = list(store.items.values())
    scores = sorted(score_of(item) for item in clips)
    edited = 0
    for item in clips:
        if item["edits"] > 0:
            edited += 1
    total = sum(scores)
    count = len(scores)
    average = 0 if count == 0 else total // count
    leaders = ranked_clips(store, 1)
    top_id = "-" if len(leaders) == 0 else leaders[0]["id"]
    return {
        "count": count,
        "edited": edited,
        "sum": total,
        "avg": average,
        "median": median_scores(scores),
        "min": 0 if count == 0 else scores[0],
        "max": 0 if count == 0 else scores[-1],
        "top": top_id,
    }


def format_stats(stats):
    return "STATS count={} edited={} sum={} avg={} median={} min={} max={} top={}".format(
        stats["count"],
        stats["edited"],
        stats["sum"],
        stats["avg"],
        stats["median"],
        stats["min"],
        stats["max"],
        stats["top"],
    )
