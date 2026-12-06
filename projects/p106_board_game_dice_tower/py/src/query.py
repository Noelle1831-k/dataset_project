"""Filtering and range scans over the recorded roll table."""

import parser
import store as store_mod


def format_roll(roll):
    body = ",".join([str(face) for face in roll["faces"]])
    return "ROLL %d %s TOTAL %d" % (roll["id"], body, roll["total"])


def cmd_query(state, tokens):
    values = parser.parse_args(tokens, 1)
    if values is None:
        return ["ERR BAD_ARGS"]
    roll = store_mod.find_roll(state, values[0])
    if roll is None:
        return ["ERR NO_ROLL"]
    return [format_roll(roll)]


def cmd_list(state, tokens):
    values = parser.parse_args(tokens, 1)
    if values is None:
        return ["ERR BAD_ARGS"]
    threshold = values[0]
    lines = []
    matched = 0
    for roll in state["rolls"]:
        if roll["total"] < threshold:
            continue
        body = ",".join([str(face) for face in roll["faces"]])
        lines.append("ROW %d %d %s" % (roll["id"], roll["total"], body))
        matched += 1
    lines.append("END %d" % matched)
    return lines
