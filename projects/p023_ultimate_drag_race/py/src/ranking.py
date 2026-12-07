"""Deterministic multi-key ranking of cars by best finishing time."""

from parser import parse_range
from store import MAX_CARS


def order_key(car):
    return (car["best"], car["id"])


def collect_ranked(cars):
    ranked = []
    for car in cars:
        if car["best"] > 0:
            ranked.append(car)
    return ranked


def do_rank(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_range(args[0], 1, MAX_CARS)
    if limit is None:
        return ["ERR ARG"]
    ranked = collect_ranked(state["cars"])
    if not ranked:
        return ["RANK EMPTY"]
    ranked.sort(key=order_key)
    out = []
    shown = 0
    for car in ranked:
        if shown >= limit:
            break
        shown += 1
        out.append(
            "RANK %d %s %d %d %d"
            % (shown, car["id"], car["best"], car["wins"], car["races"])
        )
    out.append("RANK END %d" % shown)
    return out
