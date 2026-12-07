"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, normalize_command
from store import Store
from history import History
import mutations
import query
import ranking
import analytics


def dispatch(store, history, tokens):
    name = normalize_command(tokens[0])
    args = tokens[1:]
    if name == "VAR":
        return mutations.command_var(store, history, args)
    if name == "ADD":
        return mutations.command_add(store, history, args)
    if name == "DEL":
        return mutations.command_del(store, history, args)
    if name == "UNDO":
        return mutations.command_undo(store, history, args)
    if name == "LIST":
        return query.query_list(store, args)
    if name == "RANGE":
        return query.query_range(store, args)
    if name == "RANK":
        return ranking.command_rank(store, args)
    if name == "CORR":
        return analytics.command_corr(store, args)
    if name == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return analytics.command_stats(store)
    if name == "MATRIX":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return analytics.command_matrix(store)
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    history = History()
    for raw in stream:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if len(tokens) == 1 and normalize_command(tokens[0]) == "QUIT":
            break
        for line in dispatch(store, history, tokens):
            print(line)


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
