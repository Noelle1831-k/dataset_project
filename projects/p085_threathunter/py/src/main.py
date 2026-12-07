"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import undo
import store as store_mod


def cmd_undo(store, args):
    if len(args) != 0:
        return ["ERR E_CMD"]
    event = undo(store)
    if event is None:
        return ["ERR E_EMPTY"]
    return ["OK UNDO " + str(event.eid)]


def dispatch(store, tokens):
    """Route one tokenized line to its handler; never raises."""
    cmd = tokens[0]
    rest = tokens[1:]
    if cmd == "ADD":
        return mutations.cmd_add(store, rest)
    if cmd == "UPDATE":
        return mutations.cmd_update(store, rest)
    if cmd == "DEL":
        return mutations.cmd_del(store, rest)
    if cmd == "UNDO":
        return cmd_undo(store, rest)
    if cmd == "FIND":
        return query.cmd_find(store, rest)
    if cmd == "RANK":
        return ranking.cmd_rank(store, rest)
    if cmd == "HUNT":
        return analytics.cmd_hunt(store, rest)
    if cmd == "STATS":
        return analytics.cmd_stats(store, rest)
    return ["ERR E_CMD"]


def run(text):
    store = store_mod.new_store()
    for raw in text.split("\n"):
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, tokens):
            print(line)


def main():
    run(sys.stdin.read())
    return 0


if __name__ == "__main__":
    sys.exit(main())
