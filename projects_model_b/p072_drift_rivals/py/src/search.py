"""Predicate filtering and deterministic multi-key leaderboard ranking."""


def eligible_rivals(rivals, car=None, minimum=0):
    """Select scored rivals matching optional car and total-score predicates."""
    selected = []
    for rival in rivals.values():
        if rival["runs"] < 1 or rival["total"] < minimum:
            continue
        if car is not None and rival["car"] != car:
            continue
        selected.append(rival)
    return selected


def rank_key(rival):
    """Sort by total descending, best descending, then identifier ascending."""
    return (-rival["total"], -rival["best"], rival["id"])


def leaderboard(rivals, top=10, car=None, minimum=0):
    """Return the top slice and the full eligible population size."""
    selected = eligible_rivals(rivals, car, minimum)
    selected.sort(key=rank_key)
    return selected[:top], len(selected)


def best_score(rivals, car=None):
    """Return the maximum individual total among matching rivals."""
    candidates = [rival["total"] for rival in eligible_rivals(rivals, car)]
    return max(candidates) if candidates else 0
