"""stdin -> stdout command dispatcher and session loop."""

import sys

import mutations
import query
import ranking
import analytics
from parser import tokenize
from store import Store
from history import History, apply_undo


def dispatch(store, undo, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "DEF":
        return mutations.cmd_def(store, undo, args)
    if cmd == "KEY":
        return mutations.cmd_key(store, undo, args)
    if cmd == "DEL":
        return mutations.cmd_del(store, undo, args)
    if cmd == "QUERY":
        return query.cmd_query(store, args)
    if cmd == "LIST":
        return query.cmd_list(store, args)
    if cmd == "RANK":
        return ranking.cmd_rank(store, args)
    if cmd == "STATS":
        return analytics.cmd_stats(store, args)
    if cmd == "UNDO":
        if len(args) != 0:
            return "ERR ARG"
        return apply_undo(store, undo)
    return "ERR CMD"


def run(stream):
    store = Store()
    undo = History()
    for line in stream:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        out = dispatch(store, undo, tokens)
        if out:
            sys.stdout.write(out + "\n")
    return 0


def main():
    sys.exit(run(sys.stdin))


if __name__ == "__main__":
    main()
