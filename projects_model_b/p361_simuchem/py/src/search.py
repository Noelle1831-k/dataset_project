"""Predicate filtering, multi-key ranking and leaderboard scans."""

from dataclasses import dataclass


@dataclass
class Ranked:
    """A ranked view that keeps the source experiment attached."""

    position: int
    item: object


def sort_key(reaction):
    """Canonical descending score/yield with ascending identifier ties."""
    return (-reaction.score, -reaction.last_yield, reaction.ident)


def rank_all(reactions):
    """Stable multi-key ranking over the supplied records."""
    return sorted(list(reactions), key=sort_key)


def top_k(reactions, k):
    """Return the first K ranked experiments without mutating the source."""
    ranked = rank_all(reactions)
    limit = min(max(k, 0), len(ranked))
    return [Ranked(index + 1, ranked[index]) for index in range(limit)]


def filter_range(reactions, low, high):
    """Inclusive score-range scan followed by canonical ranking."""
    if low > high:
        return []
    selected = []
    for item in reactions:
        if item.score >= low and item.score <= high:
            selected.append(item)
    return rank_all(selected)


def count_at_least(reactions, threshold):
    """Count experiments meeting a score threshold."""
    total = 0
    for item in reactions:
        if item.score >= threshold:
            total += 1
    return total
