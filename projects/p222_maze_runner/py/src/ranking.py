"""Deterministic ranking of reachable stars by distance, row and column."""

from parser import parse_int
from query import reachable_stars

MAX_NEAREST = 200


def rank_stars(game):
    items = reachable_stars(game)
    items.sort(key=lambda item: (item[0], item[1], item[2]))
    return items


def nearest_items(game, limit):
    ranked = rank_stars(game)
    if limit >= len(ranked):
        return ranked
    return ranked[:limit]


def format_nearest(items):
    parts = ["NEAREST", str(len(items))]
    for dist, r, c in items:
        parts.append(str(dist))
        parts.append(str(r))
        parts.append(str(c))
    return " ".join(parts)


def cmd_nearest(game, args):
    if len(args) != 1:
        return "ERR ARGS"
    limit = parse_int(args[0])
    if limit is None:
        return "ERR ARGS"
    if limit < 1 or limit > MAX_NEAREST:
        return "ERR RANGE"
    items = nearest_items(game, limit)
    return format_nearest(items)
