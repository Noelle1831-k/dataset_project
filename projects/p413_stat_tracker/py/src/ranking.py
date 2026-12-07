"""Deterministic top-K rankings with descending value and ascending id."""

from parser import InputError, MAX_ID, parse_int, parse_metric
from query import metric_value


def rank_players(store, args):
    if len(args) != 2:
        raise InputError("ERR SYNTAX")
    metric = parse_metric(args[0])
    limit = parse_int(args[1], 1, MAX_ID)
    roster = store.all_players()
    if not roster:
        return ["NONE"]
    decorated = []
    for player in roster:
        value = metric_value(player, metric)
        decorated.append((value, player))
    decorated.sort(key=lambda pair: (-pair[0], pair[1]["id"]))
    lines = []
    position = 1
    while position <= limit and position <= len(decorated):
        value, player = decorated[position - 1]
        lines.append("RANK %d %d %s %d" % (
            position, player["id"], player["name"], value
        ))
        position += 1
    return lines
