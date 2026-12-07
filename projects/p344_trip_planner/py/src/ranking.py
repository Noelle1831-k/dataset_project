"""Deterministic per-route ranking with mode-specific integer scores."""

from parser import parse_modes, parse_range
from query import edge_weight


def rank_routes(store, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    count = parse_range(tokens[1], 1, 200)
    mode = tokens[2]
    if count is None or not parse_modes(mode):
        return ["ERR ARG"]
    scored = []
    for route in store.sorted_routes():
        scored.append((edge_weight(route, mode), route.rid))
    scored.sort(key=lambda pair: (pair[0], pair[1]))
    chosen = scored[:count]
    lines = ["RANK %d" % len(chosen)]
    position = 1
    for score, rid in chosen:
        lines.append("S %d %d %d" % (position, rid, score))
        position += 1
    return lines
