"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, is_blank
from store import Store
from mutations import handle_add, handle_upd, handle_del, handle_goal
from query import handle_list
from ranking import handle_rank
from analytics import handle_stats
from history import handle_undo


def dispatch(store, line):
    tokens = tokenize(line)
    if len(tokens) == 0:
        return []
    cmd = tokens[0]
    if cmd == "ADD":
        return handle_add(store, tokens)
    if cmd == "UPD":
        return handle_upd(store, tokens)
    if cmd == "DEL":
        return handle_del(store, tokens)
    if cmd == "GOAL":
        return handle_goal(store, tokens)
    if cmd == "LIST":
        return handle_list(store, tokens)
    if cmd == "RANK":
        return handle_rank(store, tokens)
    if cmd == "STATS":
        return handle_stats(store)
    if cmd == "UNDO":
        return handle_undo(store)
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    for raw in stream:
        if is_blank(raw):
            continue
        line = raw.strip()
        if line == "QUIT":
            break
        for out in dispatch(store, line):
            print(out)


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
