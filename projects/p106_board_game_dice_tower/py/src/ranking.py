"""Deterministic multi-key ranking of drops: total descending, id ascending."""

import parser


def sort_key(roll):
    return (-roll["total"], roll["id"])


def ranked(state, limit):
    ordered = sorted(state["rolls"], key=sort_key)
    if limit < len(ordered):
        return ordered[:limit]
    return ordered


def cmd_rank(state, tokens):
    values = parser.parse_args(tokens, 1)
    if values is None:
        return ["ERR BAD_ARGS"]
    limit = values[0]
    if limit < 0:
        return ["ERR BAD_RANGE"]
    lines = []
    ordered = ranked(state, limit)
    position = 1
    for roll in ordered:
        lines.append("RANK %d %d %d" % (position, roll["id"], roll["total"]))
        position += 1
    lines.append("END %d" % len(ordered))
    return lines
