"""Deterministic multi-key structure ranking for TOP reports."""

import store

TYPE_WEIGHTS = (50, 40, 30, 20, 10)


def weight_for_type(type_id):
    """Return the stable category weight or the lowest weight as a fallback."""
    if type_id < 0 or type_id >= len(TYPE_WEIGHTS):
        return TYPE_WEIGHTS[-1]
    return TYPE_WEIGHTS[type_id]


def structure_score(item):
    """Level dominates; the fixed type weight breaks equal-level ties."""
    level_score = item["level"] * 1000
    return level_score + weight_for_type(item["type"])


def compare_key(item):
    """Sort key for descending score followed by ascending identifier."""
    return (-structure_score(item), item["id"])


def rank_structures(state):
    """Return a fresh list ordered by score descending, then id ascending."""
    ranked = list(state.structures)
    if not ranked:
        return ranked
    ranked.sort(key=compare_key)
    return ranked


def rank_ids(state, limit):
    return [item["id"] for item in rank_structures(state)[:limit]]


def best_structure(state):
    ranked = rank_structures(state)
    if not ranked:
        return None
    return ranked[0]
