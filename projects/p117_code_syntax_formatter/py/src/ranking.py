"""Deterministic multi-key ranking for buffer listing."""

KEYS = ("id", "lines", "chars", "issues")


def valid_key(key):
    return key in KEYS


def metric(row, key):
    if key == "lines":
        return row["lines"]
    if key == "chars":
        return row["chars"]
    if key == "issues":
        return row["issues"]
    return 0


def rank(rows, key):
    """id ascending, or metric descending with ascending id tie-break."""
    if key == "id":
        return sorted(rows, key=lambda r: r["buf"].bid)
    if key == "lines":
        return sorted(rows, key=lambda r: (-r["lines"], r["buf"].bid))
    if key == "chars":
        return sorted(rows, key=lambda r: (-r["chars"], r["buf"].bid))
    return sorted(rows, key=lambda r: (-r["issues"], r["buf"].bid))


def top(rows, key, k):
    """Rank then truncate to k rows."""
    ordered = rank(rows, key)
    if k >= len(ordered):
        return ordered
    return ordered[:k]
