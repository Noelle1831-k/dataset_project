"""Predicate filtering, multi-key ordering and top-K ranking."""
from domain import path_key


def head_num(path):
    """Numeric value of the chain head tile."""
    return path.tiles[0].num


def in_window(path, lo, hi, min_len):
    """True when the head number is inside [lo, hi] and length is sufficient."""
    number = head_num(path)
    if number < lo or number > hi:
        return False
    if path.length() < min_len:
        return False
    return True


def select_window(paths, lo, hi, min_len):
    """Sorted chains matching the numeric window predicate."""
    hits = []
    for path in paths:
        if in_window(path, lo, hi, min_len):
            hits.append(path)
    hits.sort(key=path_key)
    return hits


def top_ranked(paths, k):
    """First k chains under the deterministic leaderboard order."""
    ordered = sorted(paths, key=path_key)
    if k >= len(ordered):
        return ordered
    return ordered[:k]


def best_score(paths):
    """Highest chain score, or zero for an empty board."""
    if not paths:
        return 0
    best = 0
    for path in paths:
        if path.score > best:
            best = path.score
    return best
