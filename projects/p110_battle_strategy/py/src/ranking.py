"""Deterministic multi-key ranking for top-K unit selection."""

import parser
import store


def rank_key(unit):
    return (-unit["power"], unit["sector"], unit["id"])


def rank(world, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    limit = parser.parse_positive(tokens[1])
    if limit is None:
        return ["ERR ARGS"]
    rows = []
    for unit in world["units"]:
        if unit["status"] == store.ACTIVE:
            rows.append(unit)
    rows.sort(key=rank_key)
    if limit > len(rows):
        limit = len(rows)
    out = ["RANK %d" % limit]
    pos = 1
    for unit in rows[:limit]:
        out.append("R %d %d %s %d" % (pos, unit["id"], unit["name"], unit["power"]))
        pos += 1
    return out
