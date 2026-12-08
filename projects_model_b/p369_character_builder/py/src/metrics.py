"""Integer-only statistical rollups and canonical output formatters."""


def ordered_scores(values):
    """Return a fresh ascending score vector."""
    return sorted(int(value) for value in values)


def mean(values):
    """Return integer floor arithmetic mean, or zero for an empty vector."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Return floor middle value; even lengths average the two middles."""
    if not values:
        return 0
    ordered = ordered_scores(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Return the nearest-rank percentile using integer ceiling indices."""
    if not values:
        return 0
    ordered = ordered_scores(values)
    rank = (percent * len(ordered) + 99) // 100
    rank = max(1, min(len(ordered), rank))
    return ordered[rank - 1]


def maximum(values):
    """Return the largest score, or zero when empty."""
    return max(values) if values else 0


def minimum(values):
    """Return the smallest score, or zero when empty."""
    return min(values) if values else 0


def summary_line(scores):
    """Format compact score statistics used by the REPORT header."""
    return (f"mean={mean(scores)} median={median(scores)} "
            f"p90={percentile(scores, 90)} min={minimum(scores)} "
            f"max={maximum(scores)}")


def rank_line(rank, character):
    """Format one deterministic leaderboard row."""
    return (f"RANK rank={rank} id={character.ident} "
            f"score={character.score()} level={character.level} name={character.name}")
