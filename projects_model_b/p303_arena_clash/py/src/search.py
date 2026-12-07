"""Predicate filtering, multi-key ranking and top-K selection."""
from domain import ACTIVE, DOWN

SORTS = ("score", "wins", "damage", "id")


def matches(player, team, status):
    if team != "all" and player.team != team:
        return False
    if status == "active" and player.status != ACTIVE:
        return False
    if status == "down" and player.status != DOWN:
        return False
    return True


def sort_key(player, mode):
    if mode == "wins":
        return (-player.wins, -player.score(), -player.damage, player.pid)
    if mode == "damage":
        return (-player.damage, -player.score(), -player.wins, player.pid)
    if mode == "id":
        return (player.pid,)
    return (-player.score(), -player.wins, -player.damage, player.pid)


def rank_players(players, team, status, mode, limit):
    eligible = [p for p in players if matches(p, team, status)]
    ordered = sorted(eligible, key=lambda p: sort_key(p, mode))
    return ordered[:limit]
