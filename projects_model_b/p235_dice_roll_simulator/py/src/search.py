"""Predicate scanning, multi-key ranking and top-K leaderboard selection."""

def filter_by_sum(records, low, high):
    """Keep records whose sum falls inside the inclusive [low, high] window."""
    kept = []
    for record in records:
        if record["sum"] >= low and record["sum"] <= high:
            kept.append(record)
    return kept

def rank_key(record):
    """Stable ranking key: score descending, sum descending, id ascending."""
    return (-record["score"], -record["sum"], record["id"])

def sort_rolls(records):
    """Multi-key sort of roll records without mutating the input list."""
    return sorted(records, key=rank_key)

def leaderboard(records, k):
    """Render the best k records as RANK lines."""
    ranked = sort_rolls(records)[:k]
    lines = []
    position = 0
    for record in ranked:
        position += 1
        lines.append("RANK %d ID=%d SCORE=%d SUM=%d" % (
            position, record["id"], record["score"], record["sum"]))
    return lines

def scan_extremes(records):
    """Return (best_sum, worst_sum) for a non-empty record list."""
    best = records[0]["sum"]
    worst = records[0]["sum"]
    for record in records:
        if record["sum"] > best:
            best = record["sum"]
        if record["sum"] < worst:
            worst = record["sum"]
    return best, worst
