"""Deterministic multi-key ranking and integer median helpers."""

import parser as P


def area_of(item):
    return item["w"] * item["h"]


def rank_key(item):
    return (-area_of(item), item["id"])


def top_items(state, k):
    ranked = sorted(state["items"], key=rank_key)
    if k >= len(ranked):
        return ranked
    return ranked[:k]


def handle(state, toks):
    if not P.argc_is(toks, (2,)):
        return ["ERR E_SYNTAX"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    k = P.to_int(toks[1])
    if k is None:
        return ["ERR E_ARG"]
    if not P.in_range(k, 1, 64):
        return ["ERR E_ARG"]
    rows = top_items(state, k)
    lines = ["TOP %d" % len(rows)]
    for it in rows:
        lines.append("%s %d" % (it["id"], area_of(it)))
    return lines


def sorted_areas(state):
    areas = [area_of(it) for it in state["items"]]
    areas.sort()
    return areas


def median_area(areas):
    n = len(areas)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return areas[mid]
    return (areas[mid - 1] + areas[mid]) // 2


def max_area(state):
    best = 0
    for it in state["items"]:
        val = area_of(it)
        if val > best:
            best = val
    return best
