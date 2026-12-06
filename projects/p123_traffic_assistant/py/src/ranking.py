"""Deterministic congestion ranking with id tie-breaking."""

from parser import exact_args, parse_int
from store import sorted_roads


def congestion_score(road):
    return road["flow"] * 2 + road["accident"] * 500 + (10000 - road["quality"])


def ranked_roads(state):
    rows = sorted_roads(state)
    rows.sort(key=lambda road: (-congestion_score(road), road["id"]))
    return rows


def command_top(state, args):
    if not exact_args(args, 1):
        return ["ERR ARGS"]
    limit = parse_int(args[0])
    if limit is None:
        return ["ERR NUM"]
    if limit < 1 or limit > 50:
        return ["ERR RANGE"]
    output = []
    rows = ranked_roads(state)
    position = 0
    for road in rows:
        if position >= limit:
            break
        position += 1
        score = congestion_score(road)
        output.append("RANK " + str(position) + " " + road["id"] + " " + str(score))
    output.append("END")
    return output
