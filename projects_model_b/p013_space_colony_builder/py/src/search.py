"""Predicate scanning and deterministic multi-key colony ordering."""
from domain import colony_score


def rank_key(colony):
    """Composite descending-score and ascending-identifier sort key."""
    return (-colony_score(colony), colony.ident)


def rank_colonies(colonies):
    """Return colonies sorted by score descending, then identifier ascending."""
    return sorted(colonies, key=rank_key)


def top_colonies(colonies, limit=5):
    """Slice a ranked collection to the leaderboard limit with an early break."""
    if limit <= 0:
        return []
    ranked = rank_colonies(colonies)
    selected = []
    for colony in ranked:
        if len(selected) >= limit:
            break
        selected.append(colony)
    return selected


def find_by_score(colonies, minimum):
    """Filter colonies meeting an absolute score threshold."""
    return [colony for colony in colonies if colony_score(colony) >= minimum]
