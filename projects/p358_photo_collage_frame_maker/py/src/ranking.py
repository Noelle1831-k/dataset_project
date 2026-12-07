"""Deterministic top-K ranking with explicit tie-breaking."""

import parser
import store


def rank_key(place):
    return (-store.area_of(place), place.pid)


def select_top(places, limit):
    remaining = list(places)
    chosen = []
    while remaining and len(chosen) < limit:
        best = remaining[0]
        best_index = 0
        for i in range(1, len(remaining)):
            cand = remaining[i]
            if rank_key(cand) < rank_key(best):
                best = cand
                best_index = i
        chosen.append(best)
        remaining.pop(best_index)
    return chosen


def cmd_rank(state, args):
    vals = parser.int_args(args, 1)
    if vals is None:
        return "ERR E_ARGS"
    limit = vals[0]
    if limit < 1 or limit > 1000:
        return "ERR E_RANGE"
    if not state.has_canvas():
        return "ERR E_NO_CANVAS"
    chosen = select_top(state.places.values(), limit)
    lines = ["RANK %d" % len(chosen)]
    for place in chosen:
        lines.append("R %d %d" % (place.pid, store.area_of(place)))
    return "\n".join(lines)
