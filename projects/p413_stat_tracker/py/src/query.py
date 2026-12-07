"""Inclusive metric range filtering and deterministic result formatting."""

from parser import InputError, MAX_METRIC, parse_int, parse_metric


def metric_value(player, metric):
    if metric == "goals":
        return player["goals"]
    if metric == "assists":
        return player["assists"]
    if metric == "saves":
        return player["saves"]
    return player["goals"] + player["assists"] + player["saves"]


def format_player(player):
    return "PLAYER %d %s %d %d %d" % (
        player["id"], player["name"], player["goals"],
        player["assists"], player["saves"]
    )


def query_range(store, args):
    if len(args) != 3:
        raise InputError("ERR SYNTAX")
    metric = parse_metric(args[0])
    low = parse_int(args[1], 0, MAX_METRIC)
    high = parse_int(args[2], 0, MAX_METRIC)
    if low > high:
        raise InputError("ERR ARG")
    results = []
    for player in store.all_players():
        value = metric_value(player, metric)
        if value < low:
            continue
        if value > high:
            continue
        results.append(format_player(player))
    if not results:
        return ["NONE"]
    return results
