"""Deterministic multi-key ranking with stable tie-breaking."""

import store
from parser import parse_int

KEYS = ("heat", "crimes", "crew", "level")


def key_value(node, key):
    if key == "heat":
        return node.heat
    if key == "crimes":
        return node.crimes
    if key == "crew":
        return node.crew
    return node.level


def compare(a, b, key):
    """Ranking comparator: key desc, crimes desc, id asc."""
    va = key_value(a, key)
    vb = key_value(b, key)
    if va != vb:
        return -1 if va > vb else 1
    if a.crimes != b.crimes:
        return -1 if a.crimes > b.crimes else 1
    if a.did != b.did:
        return -1 if a.did < b.did else 1
    return 0


def sort_nodes(nodes, key):
    """In-place insertion sort keeps the comparator semantics explicit."""
    result = list(nodes)
    i = 1
    while i < len(result):
        cur = result[i]
        j = i - 1
        while j >= 0 and compare(result[j], cur, key) > 0:
            result[j + 1] = result[j]
            j -= 1
        result[j + 1] = cur
        i += 1
    return result


def rank(world, tokens):
    """Produce RANK output lines for the requested top-k slice."""
    if len(tokens) != 3:
        return ["ERR RANK_ARGS"]
    k = parse_int(tokens[1])
    key = tokens[2]
    if key not in KEYS:
        return ["ERR RANK_KEY"]
    if k is None or k < 1 or k > 64:
        return ["ERR RANK_K"]
    ordered = sort_nodes(world.ordered(), key)
    if k < len(ordered):
        ordered = ordered[:k]
    lines = ["RANK %d" % len(ordered)]
    pos = 1
    for node in ordered:
        lines.append("R %d %d %d %d" % (pos, node.did, key_value(node, key), node.crimes))
        pos += 1
    return lines
