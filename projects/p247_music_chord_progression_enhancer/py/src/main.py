"""Command router and the stdin -> stdout execution loop."""

import sys

from analytics import op_analyze, op_stats
from history import History
from mutations import op_add, op_del, op_load, op_set
from parser import valid_id
from query import op_show
from ranking import op_rank, op_suggest
from store import Store


def dispatch(store, hist, line):
    toks = line.split()
    if len(toks) == 0:
        return []
    cmd = toks[0]
    args = toks[1:]
    if cmd == "LOAD":
        return op_load(store, hist, args)
    if cmd == "ADD":
        return op_add(store, hist, args)
    if cmd == "SET":
        return op_set(store, hist, args)
    if cmd == "DEL":
        return op_del(store, hist, args)
    if cmd == "SUGGEST":
        return op_suggest(store, args)
    if cmd == "ANALYZE":
        return op_analyze(store, args)
    if cmd == "SHOW":
        return op_show(store, args)
    if cmd == "RANK":
        return op_rank(store, args)
    if cmd == "STATS":
        return op_stats(store, args)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        label = hist.undo(store)
        if label is None:
            return ["ERR EMPTY"]
        return ["OK UNDO " + label]
    if cmd == "QUIT":
        return None
    return ["ERR UNKNOWN_CMD"]


def run(stream):
    store = Store()
    hist = History()
    for raw in stream:
        line = raw.strip()
        if len(line) == 0:
            continue
        result = dispatch(store, hist, line)
        if result is None:
            break
        for out in result:
            print(out)
    return 0


def main():
    code = run(sys.stdin)
    return code


if __name__ == "__main__":
    sys.exit(main())
