"""Predicate filtering, deterministic ranking and top-K selection."""

from domain import SORTS


def matching(heroes, class_name=None, status=None, min_score=None, max_hp=None):
    """Return id-ordered heroes satisfying every supplied predicate."""
    selected = []
    for hero in heroes:
        if class_name is not None and hero["class"] != class_name:
            continue
        if status is not None and hero["status"] != status:
            continue
        if min_score is not None and hero["score"] < min_score:
            continue
        if max_hp is not None and hero["hp"] > max_hp:
            continue
        selected.append(hero)
    return sorted(selected, key=lambda item: item["id"])


def rank_key(field):
    """Create a descending primary, descending score, ascending id key."""
    if field not in SORTS:
        field = "score"
    return lambda hero: (-hero[field], -hero["score"], hero["id"])


def leaderboard(heroes, top, field):
    """Select the first `top` records using the canonical multi-key ordering."""
    ordered = sorted(heroes, key=rank_key(field))
    return ordered[:top]
