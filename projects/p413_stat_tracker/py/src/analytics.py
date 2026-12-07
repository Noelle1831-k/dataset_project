"""Aggregate roster totals and integer-floor averages."""

from parser import InputError
from query import metric_value


def totals(store):
    goals = 0
    assists = 0
    saves = 0
    for player in store.all_players():
        goals += player["goals"]
        assists += player["assists"]
        saves += player["saves"]
    points = goals + assists + saves
    return goals, assists, saves, points


def format_stats(store, args):
    if len(args) != 0:
        raise InputError("ERR SYNTAX")
    count = store.count()
    goals, assists, saves, points = totals(store)
    if count == 0:
        return ["STATS 0 0 0 0 0 0 0 0 0"]
    avg_goals = goals // count
    avg_assists = assists // count
    avg_saves = saves // count
    avg_points = points // count
    return ["STATS %d %d %d %d %d %d %d %d %d" % (
        count, goals, assists, saves, points,
        avg_goals, avg_assists, avg_saves, avg_points
    )]


def leader(store, metric):
    """Return the top player for a metric, preserving ranking tie rules."""
    roster = store.all_players()
    best = None
    best_value = -1
    for player in roster:
        value = metric_value(player, metric)
        if value > best_value or value == best_value and (
                best is None or player["id"] < best["id"]):
            best = player
            best_value = value
    return best, best_value
