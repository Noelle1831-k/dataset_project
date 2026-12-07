"""Deterministic multi-key ranking used by the RANK command."""

from parser import parse_bounded


def rank_rows(items):
    rows = sorted(items, key=lambda item: (-item["score"], item["id"]))
    return rows


def cmd_rank(tokens, store):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    status, limit = parse_bounded(tokens[0], 1, 1000000)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR RANGE"
    rows = rank_rows(store.sorted_items())
    returned = len(rows)
    if limit < returned:
        returned = limit
    lines = ["RANK %d" % returned]
    pos = 1
    index = 0
    while index < returned:
        item = rows[index]
        lines.append("R %d %d %d" % (pos, item["id"], item["score"]))
        pos += 1
        index += 1
    return "\n".join(lines)
