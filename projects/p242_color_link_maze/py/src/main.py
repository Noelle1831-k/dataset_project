"""Command router and the stdin -> stdout execution loop."""

import sys

from parser import dim_ok, parse_args, parse_int, parse_path, tokenize
from store import Store
import analytics
import history
import mutations
import query

KNOWN = ("INIT", "NODE", "LINK", "UNDO", "QUERY", "SCORE", "STATS")


def dispatch(store, tokens):
    cmd = tokens[0]
    if cmd == "INIT":
        values = parse_args(tokens[1:], 2)
        if values is None:
            return ["ERR ARGS"]
        rows = values[0]
        cols = values[1]
        if not dim_ok(rows) or not dim_ok(cols):
            return ["ERR RANGE"]
        store.reset(rows, cols)
        return ["OK INIT %d %d" % (rows, cols)]
    if cmd not in KNOWN:
        return ["ERR CMD"]
    if not store.inited:
        return ["ERR NOINIT"]
    if cmd == "NODE":
        values = parse_args(tokens[1:], 3)
        if values is None:
            return ["ERR ARGS"]
        status, lines = mutations.apply_node(store, values[0], values[1], values[2])
        return lines
    if cmd == "LINK":
        if len(tokens) < 3:
            return ["ERR ARGS"]
        color = parse_int(tokens[1])
        count = parse_int(tokens[2])
        if color is None or count is None:
            return ["ERR ARGS"]
        if count < 0 or count > 200000:
            return ["ERR ARGS"]
        coords = parse_path(tokens[3:], count * 2)
        if coords is None:
            return ["ERR ARGS"]
        status, lines = mutations.apply_link(store, color, coords)
        return lines
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        line = history.undo(store)
        if line is None:
            return ["ERR EMPTY"]
        return [line]
    if cmd == "QUERY":
        status, lines = query.handle_query(store, tokens)
        return lines
    if cmd == "SCORE":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return ["SCORE %d" % analytics.compute_score(store)]
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return [analytics.format_stats(store)]
    return ["ERR CMD"]


def run_stream(lines):
    store = Store()
    out = []
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, tokens):
            out.append(line)
    return out


def main():
    data = sys.stdin.read()
    for line in run_stream(data.splitlines()):
        print(line)


if __name__ == "__main__":
    main()
