"""Aggregate report: margin, leader, integer mean, lower median, best scorer."""

import ranking


def player_points(state):
    values = []
    for player in state["players"]:
        values.append(player["points"])
    return values


def mean_of(values):
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def margin_of(state):
    diff = state["score"]["HOME"] - state["score"]["AWAY"]
    if diff < 0:
        return -diff
    return diff


def leader_of(state):
    if state["score"]["HOME"] > state["score"]["AWAY"]:
        return "HOME"
    if state["score"]["AWAY"] > state["score"]["HOME"]:
        return "AWAY"
    return "TIE"


def best_scorer(state):
    ordered = ranking.ranked_players(state["players"])
    if len(ordered) == 0:
        return "NONE"
    return ordered[0]["name"]


def stats_command(state, args):
    if not state["ready"]:
        return ["ERR NOINIT"]
    if len(args) != 0:
        return ["ERR ARGS"]
    total = state["score"]["HOME"] + state["score"]["AWAY"]
    values = player_points(state)
    line = "STATS ticks=%d home=%d away=%d margin=%d leader=%s total=%d mean=%d median=%d best=%s" % (
        state["tick"], state["score"]["HOME"], state["score"]["AWAY"], margin_of(state),
        leader_of(state), total, mean_of(values), lower_median(values), best_scorer(state))
    return [line]
