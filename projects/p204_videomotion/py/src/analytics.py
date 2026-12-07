"""Integer-only aggregate statistics for the motion timeline."""

from query import covering_span


def median_score(scores):
    """Lower-middle median with exact integer averaging for even counts."""
    if not scores:
        return 0
    ordered = sorted(scores)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summarize(store):
    """Compute count, duration, coverage, mean and median score."""
    events = store.all_events()
    if not events:
        return 0, 0, 0, 0, 0
    total_duration = 0
    total_score = 0
    scores = []
    for event in events:
        total_duration += event.duration()
        total_score += event.score
        scores.append(event.score)
    count = len(events)
    coverage = covering_span(events)
    mean_score = total_score // count
    median = median_score(scores)
    return count, total_duration, coverage, mean_score, median
