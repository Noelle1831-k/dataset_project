"""Deterministic integer scoring and multi-key route ranking."""

from parser import MODES


def compute_score(route):
    minutes = route["minutes"]
    traffic = route["traffic"]
    effective = minutes + (minutes * traffic) // 200
    penalty = MODES[route["mode"]]
    score = effective * 100
    score += route["dist"] // 20
    score += route["cost"] // 2
    score += penalty
    return score


def route_key(route):
    return (compute_score(route), route["id"])


def sorted_for_rank(routes):
    ordered = list(routes)
    index = 1
    while index < len(ordered):
        current = ordered[index]
        cursor = index - 1
        while cursor >= 0 and route_key(ordered[cursor]) > route_key(current):
            ordered[cursor + 1] = ordered[cursor]
            cursor -= 1
        ordered[cursor + 1] = current
        index += 1
    return ordered


def top_routes(store, mode, limit):
    candidates = []
    for rid in store.ids():
        route = store.get(rid)
        if mode == "*" or route["mode"] == mode:
            candidates.append(route)
    ordered = sorted_for_rank(candidates)
    return ordered[:limit]
