"""Deterministic multi-key ranking for candidate targets."""

from store import ACTIVE


def rank_score(target):
    """Integer mission value used as the primary ordering key."""
    return target["priority"] * 1000 + target["value"] * 2 - target["distance"]


def ordering_key(target):
    """A total-order tuple: score, priority, value, near distance, identifier."""
    return (-rank_score(target), -target["priority"], -target["value"],
            target["distance"], target["id"])


def rank_targets(targets, limit):
    """Sort a candidate list and return at most limit entries."""
    ordered = sorted(targets, key=ordering_key)
    if len(ordered) > limit:
        return ordered[:limit]
    return ordered


def best_active(state):
    """Return the highest-ranked active target, or None for an empty board."""
    candidates = []
    for target in state["targets"]:
        if target["status"] == ACTIVE:
            candidates.append(target)
    if not candidates:
        return None
    return rank_targets(candidates, 1)[0]
