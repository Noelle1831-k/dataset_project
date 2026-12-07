"""Filtering, range scans and listing queries."""

import store
from parser import parse_int, parse_range


def row(node):
    """Render a district as one protocol row."""
    return "D %d %s %d %d %d %d" % (
        node.did, node.name, node.heat, node.crew, node.crimes, node.level)


def listing(nodes):
    """Header plus ascending-id rows for a filtered set."""
    lines = ["LIST %d" % len(nodes)]
    for node in nodes:
        lines.append(row(node))
    return lines


def by_id(world, tokens):
    if len(tokens) != 3:
        return ["ERR QUERY_ARGS"]
    did = parse_range(tokens[2], 1, 1000000)
    if did is None:
        return ["ERR RANGE"]
    node = world.find(did)
    if node is None:
        return ["ERR NO_ID"]
    return [row(node)]


def by_name(world, tokens):
    if len(tokens) != 3:
        return ["ERR QUERY_ARGS"]
    node = world.find_by_name(tokens[2])
    if node is None:
        return ["ERR NO_ID"]
    return [row(node)]


def by_heat(world, tokens):
    if len(tokens) != 4:
        return ["ERR QUERY_ARGS"]
    lo = parse_range(tokens[2], 0, store.MAX_HEAT)
    hi = parse_range(tokens[3], 0, store.MAX_HEAT)
    if lo is None or hi is None:
        return ["ERR RANGE"]
    if lo > hi:
        return ["ERR RANGE"]
    hits = []
    for node in world.ordered():
        if node.heat >= lo and node.heat <= hi:
            hits.append(node)
    return listing(hits)


def by_crimes(world, tokens):
    if len(tokens) != 3:
        return ["ERR QUERY_ARGS"]
    minimum = parse_range(tokens[2], 0, store.MAX_CRIMES)
    if minimum is None:
        return ["ERR RANGE"]
    hits = []
    for node in world.ordered():
        if node.crimes >= minimum:
            hits.append(node)
    return listing(hits)


def by_level(world, tokens):
    if len(tokens) != 3:
        return ["ERR QUERY_ARGS"]
    level = parse_range(tokens[2], 1, store.MAX_LEVEL)
    if level is None:
        return ["ERR RANGE"]
    hits = []
    for node in world.ordered():
        if node.level == level:
            hits.append(node)
    return listing(hits)


MODES = {
    "id": by_id,
    "name": by_name,
    "heat": by_heat,
    "crimes": by_crimes,
    "level": by_level,
}


def dispatch(world, tokens):
    """Route a QUERY command by its mode token."""
    if len(tokens) < 2:
        return ["ERR QUERY_ARGS"]
    mode = tokens[1]
    if mode not in MODES:
        return ["ERR QUERY_MODE"]
    handler = MODES[mode]
    return handler(world, tokens)
