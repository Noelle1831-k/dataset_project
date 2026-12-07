"""Predicate filters, range scans and multi-key leaderboards."""

from domain import OWNERS, TERRAINS
from lexer import int_arg, token_arg
from metrics import render_board, render_filter
from ops import ok


def filter_territories(registry, terrain=None, owner=None):
    """Scan every province and retain predicate matches in id order."""
    hits = []
    for territory in registry.all():
        if terrain is not None and territory.terrain != terrain:
            continue
        if owner is not None and territory.owner != owner:
            continue
        hits.append(territory)
    return hits


def rank_by_power(registry):
    """Stable multi-key sort: power descending, then territory id ascending."""
    return sorted(registry.all(), key=lambda t: (-t.power(), t.tid))


def take_range(items, start, stop):
    """Clamped half-open slice used by the top-K leaderboard."""
    if start < 0:
        start = 0
    if stop > len(items):
        stop = len(items)
    if start >= stop:
        return []
    return items[start:stop]


def handle_filter(args):
    terrain = None
    owner = None
    if "terrain" in args:
        terrain = token_arg(args, "terrain", tuple(TERRAINS))
    if "owner" in args:
        owner = token_arg(args, "owner", OWNERS)
    hits = filter_territories(args["registry"], terrain, owner)
    return ok(render_filter(hits))


def handle_leaderboard(args):
    k = int_arg(args, "k", 1, 12)
    ranked = rank_by_power(args["registry"])
    return ok(render_board(k, take_range(ranked, 0, k)))
