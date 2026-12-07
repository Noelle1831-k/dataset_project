"""Aggregate roster statistics and report formatting."""

from parser import trunc_div
from ranking import bias_of, best_player, predict_score
from store import player_count, total_actual, total_games


def skill_values(store):
    values = []
    for player in store["players"]:
        values.append(player["skill"])
    values.sort()
    return values


def average_skill(store):
    count = player_count(store)
    if count == 0:
        return 0
    total = 0
    for player in store["players"]:
        total += player["skill"]
    return total // count


def median_skill(store):
    values = skill_values(store)
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def average_actual(store):
    games = total_games(store)
    if games == 0:
        return 0
    return total_actual(store) // games


def outlier_player(store):
    best_pid = 0
    best_gap = -1
    for player in store["players"]:
        gap = abs(bias_of(player))
        if gap > best_gap:
            best_gap = gap
            best_pid = player["pid"]
        elif gap == best_gap and player["pid"] < best_pid:
            best_pid = player["pid"]
    return best_pid


def predicted_total(store, gtype):
    total = 0
    count = player_count(store)
    for player in store["players"]:
        total += predict_score(player, gtype, count)
    return total


def stats_line(store):
    return "STATS players={} games={} avg_skill={} median_skill={} avg_actual={} best={} outlier={}".format(
        player_count(store),
        total_games(store),
        average_skill(store),
        median_skill(store),
        average_actual(store),
        best_player(store, "ARENA"),
        outlier_player(store),
    )


def normalized_average(store):
    count = player_count(store)
    if count == 0:
        return 0
    return trunc_div(predicted_total(store, "ARENA"), count)
