"""Deterministic area ranking with layer and identifier tie-breaking."""

from parser import OK_STATUS, int_error, parse_ints
from store import ID_FIELD, L_FIELD, area


def rank_key(item):
    return (-area(item), item[L_FIELD], item[ID_FIELD])


def rank_top(shapes, k):
    ordered = sorted(shapes, key=rank_key)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def format_top(entries):
    if not entries:
        return "TOP 0 -"
    parts = []
    for item in entries:
        parts.append("%s:%d" % (item[ID_FIELD], area(item)))
    return "TOP %d %s" % (len(entries), ",".join(parts))


def apply_top(state, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    status, values = parse_ints(tokens[1:], [(1, 4096)])
    if status != OK_STATUS:
        return [int_error(status)]
    entries = rank_top(state["shapes"], values[0])
    return [format_top(entries)]


def sorted_areas(shapes):
    areas = []
    for item in shapes:
        areas.append(area(item))
    areas.sort()
    return areas
