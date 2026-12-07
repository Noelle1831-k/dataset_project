"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history as history_mod
import mutations
import parser
import query
import ranking
from store import Battlefield, MAX_CAP


def cmd_init(bf, hist, args):
    if len(args) != 3:
        return ["ERR ARGS"]
    width = parser.parse_uint(args[0])
    height = parser.parse_uint(args[1])
    cap = parser.parse_uint(args[2])
    if width is None or height is None or cap is None:
        return ["ERR ARGS"]
    if width < 1 or width > 200 or height < 1 or height > 200:
        return ["ERR RANGE"]
    if cap < 1 or cap > MAX_CAP:
        return ["ERR RANGE"]
    bf.reset(width, height, cap, True)
    hist.clear()
    return ["OK %d %d" % (width, height)]


def dispatch(bf, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "INIT":
        return cmd_init(bf, hist, args)
    if not bf.initialized:
        return ["ERR NO_INIT"]
    if cmd == "RECRUIT":
        line, record = mutations.recruit(bf, args)
        if record is not None:
            hist.push(record)
        return [line]
    if cmd == "MOVE":
        line, record = mutations.move(bf, args)
        if record is not None:
            hist.push(record)
        return [line]
    if cmd == "ACT":
        line, record = mutations.act(bf, args)
        if record is not None:
            hist.push(record)
        return [line]
    if cmd == "UNDO":
        if args:
            return ["ERR ARGS"]
        return [history_mod.undo(bf, hist)]
    if cmd == "QUERY":
        return query.range_scan(bf, args)
    if cmd == "RANK":
        return ranking.rank(bf, args)
    if cmd == "STATS":
        if args:
            return ["ERR ARGS"]
        return analytics.stats(bf)
    return ["ERR BAD_CMD"]


def run():
    bf = Battlefield()
    hist = history_mod.History()
    out = []
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        lines = dispatch(bf, hist, tokens)
        for line in lines:
            out.append(line)
    if out:
        sys.stdout.write("\n".join(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(run())
