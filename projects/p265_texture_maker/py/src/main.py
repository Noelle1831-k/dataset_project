"""Command router and the stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import mutations
import parser
import query
import ranking
from history import History


def dispatch(canvas, history, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "NEW":
        return mutations.do_new(canvas, args, history)
    if command == "SET":
        return canvas, mutations.do_set(canvas, history, args)
    if command == "RECT":
        return canvas, mutations.do_rect(canvas, history, args)
    if command == "NOISE":
        return canvas, mutations.do_noise(canvas, history, args)
    if command == "BLEND":
        return canvas, mutations.do_blend(canvas, history, args)
    if command == "UNDO":
        steps = parser.int_arg(args, 0)
        if steps is None:
            return canvas, "ERR ARG"
        if steps < 0 or steps > 100000:
            return canvas, "ERR RANGE"
        if canvas is None:
            return canvas, "ERR NO_CANVAS"
        restored = history.undo(canvas, steps)
        return canvas, "OK UNDO %d" % restored
    if command == "STAT":
        region, err = query.resolve_region(canvas, args)
        if err is not None:
            return canvas, err
        return canvas, analytics.region_report(canvas, region)
    if command == "RANK":
        if canvas is None:
            return canvas, "ERR NO_CANVAS"
        limit = parser.int_arg(args, 0)
        if limit is None:
            return canvas, "ERR ARG"
        if limit < 1 or limit > ranking.MAX_RANK:
            return canvas, "ERR RANGE"
        return canvas, ranking.rank_report(canvas, limit)
    if command == "STATS":
        return canvas, analytics.stats_report(canvas)
    return canvas, "ERR UNKNOWN"


def run(lines):
    canvas = None
    history = History()
    for line in lines:
        if parser.is_blank(line):
            continue
        tokens = parser.tokenize(line)
        if tokens[0].upper() == "QUIT":
            break
        try:
            canvas, reply = dispatch(canvas, history, tokens)
        except (ValueError, IndexError, TypeError):
            reply = "ERR ARG"
        print(reply)
    return 0


def main():
    data = sys.stdin.read()
    return run(data.split("\n"))


if __name__ == "__main__":
    sys.exit(main())
