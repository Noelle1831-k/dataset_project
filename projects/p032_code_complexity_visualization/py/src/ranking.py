"""Deterministic complexity scoring and top-k ranking."""

import parser
import store


def score(state, item):
    depth = store.depth_of(state, item["id"])
    return item["loc"] + item["cc"] * 10 + depth * 25 + item["dup"] // 100


def risk(state, item):
    depth = store.depth_of(state, item["id"])
    if item["cc"] >= 15 or depth >= 4 or item["dup"] >= 3000:
        return "HIGH"
    if item["cc"] >= 8 or depth >= 3 or item["dup"] >= 1500:
        return "MED"
    return "LOW"


def ranked(state):
    items = [item for item in state["items"].values()]
    items.sort(key=lambda item: (-score(state, item), item["id"]))
    return items


def top(state, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    count = parser.parse_int(tokens[1])
    if count is None:
        return ["ERR SYNTAX"]
    if count < 1 or count > 1000000:
        return ["ERR VALUE"]
    items = ranked(state)[:count]
    lines = ["TOP " + str(len(items))]
    for position, item in enumerate(items, 1):
        lines.append("RANK %d %d %d" % (position, item["id"], score(state, item)))
    lines.append("END")
    return lines
