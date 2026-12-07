"""Predicate filtering, deterministic multi-key sorting and top-K shortlisting."""
import functools
from domain import ROLE_ANY


def matches(player, role, min_skill):
    """Apply the role and minimum-skill predicates with short-circuit logic."""
    if role != ROLE_ANY and player["role"] != role:
        return False
    return player["skill"] >= min_skill


def sort_value(player, key):
    """Extract the primary sort value for a supported shortlist key."""
    if key == "score":
        return player["score"]
    if key == "skill":
        return player["skill"]
    if key == "age":
        return player["age"]
    if key == "fee":
        return player["fee"]
    return player["name"]


def compare_players(left, right, key, order):
    """Compare primary keys, always breaking ties by ascending player ID."""
    left_value = sort_value(left, key)
    right_value = sort_value(right, key)
    if left_value != right_value:
        if order == "asc":
            return -1 if left_value < right_value else 1
        return -1 if left_value > right_value else 1
    if left["id"] == right["id"]:
        return 0
    return -1 if left["id"] < right["id"] else 1


def rank_players(players, key, order):
    """Sort a copied list without mutating the caller's collection."""
    ranking = list(players)
    ranking.sort(key=functools.cmp_to_key(
        lambda left, right: compare_players(left, right, key, order)
    ))
    return ranking


def shortlist(players, role, min_skill, key, order, limit):
    """Scan, filter, rank and optionally truncate the candidate pool."""
    selected = []
    for player in players:
        if matches(player, role, min_skill):
            selected.append(player)
    ranked = rank_players(selected, key, order)
    if limit > 0 and len(ranked) > limit:
        ranked = ranked[:limit]
    return ranked
