"""stdin -> stdout command loop and dispatcher."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import split_line
from store import Store


def dispatch(store, tokens):
    """Route one non-empty protocol line to its command module."""
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return mutations.cmd_add(store, args)
    if command == "UPD":
        return mutations.cmd_update(store, args)
    if command == "DEL":
        return mutations.cmd_delete(store, args)
    if command == "UNDO":
        return history.cmd_undo(store, args)
    if command == "LIST":
        return query.cmd_list(store, args)
    if command == "PLAN":
        return ranking.cmd_plan(store, args)
    if command == "RANK":
        return ranking.cmd_rank(store, args)
    if command == "STATS":
        return analytics.cmd_stats(store, args)
    return ["ERR CMD"]


def main():
    store = Store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = split_line(line)
        if tokens[0] == "QUIT":
            break
        for out in dispatch(store, tokens):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
