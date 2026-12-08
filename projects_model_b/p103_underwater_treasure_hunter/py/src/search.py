"""Predicate filtering, multi-key sorting and top-K selection."""


def filter_artifacts(finds, min_value):
    """Return valued finds in descending value, ascending id order."""
    chosen = [item for item in finds if item.value >= min_value]
    chosen.sort(key=lambda item: (-item.value, item.ident))
    return chosen


def top_artifacts(finds, min_value, limit):
    return filter_artifacts(finds, min_value)[:limit]


def ranked_runs(runs):
    """Sort archived runs by score descending then run id ascending."""
    ordered = list(runs)
    ordered.sort(key=lambda item: (-item.score, item.run))
    return ordered


def top_runs(runs, limit):
    return ranked_runs(runs)[:limit]


def collected_count(finds):
    total = 0
    for item in finds:
        if item.collected:
            total += 1
    return total
