"""Aggregate network statistics with exact integer mean and median."""

from query import predict_score


def collect_scores(store, hour):
    """Predicted scores of every registered segment, ascending by id."""
    scores = []
    for segment in store.all_segments():
        scores.append(predict_score(segment, hour))
    return scores


def integer_mean(values):
    """Floor mean of a non-negative integer list; 0 for an empty list."""
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def integer_median(values):
    """Middle value, averaging the two centres by floor for even counts."""
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    if count % 2 == 1:
        return ordered[count // 2]
    lower = ordered[count // 2 - 1]
    upper = ordered[count // 2]
    return (lower + upper) // 2


def peak_score(values):
    """Maximum score, using 0 as the identity for an empty network."""
    peak = 0
    for value in values:
        if value > peak:
            peak = value
    return peak


def format_stats(store, hour):
    """STATS <segments> <observations> <incidents> <mean> <max> <median>."""
    scores = collect_scores(store, hour)
    count = store.size()
    mean = integer_mean(scores)
    peak = peak_score(scores)
    median = integer_median(scores)
    fields = [
        str(count),
        str(store.obs_total),
        str(store.inc_total),
        str(mean),
        str(peak),
        str(median),
    ]
    return "STATS " + " ".join(fields)
