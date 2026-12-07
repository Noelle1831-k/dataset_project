"""Leaderboard ordering with deterministic secondary keys."""

import parser
import store


def collect(garage):
    rows = []
    for drv in garage["drivers"]:
        if drv["best_total"] >= 0:
            rows.append((drv["best_total"], drv["id"], drv["best_lap"]))
    rows.sort()
    return rows


def do_rank(garage, tokens):
    limit = 64
    if len(tokens) == 2:
        limit = parser.parse_int(tokens[1], 1, 64)
        if limit is None:
            return "ERR BAD_LIMIT"
    elif len(tokens) != 1:
        return "ERR SYNTAX"
    rows = collect(garage)
    count = len(rows)
    if count > limit:
        count = limit
    out = ["RANK %d" % count]
    pos = 0
    while pos < count:
        row = rows[pos]
        out.append("#%d %s %d %d" % (pos + 1, row[1], row[0], row[2]))
        pos += 1
    return "\n".join(out)


def fastest(garage):
    rows = collect(garage)
    if len(rows) == 0:
        return None
    return rows[0]
