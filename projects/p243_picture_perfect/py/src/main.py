"""Picture Perfect CLI: stdin line protocol dispatcher and main loop."""

import sys

from parser import split_line
from store import Store
import mutations
import history
import query
import ranking
import analytics


def dispatch(store, tokens):
    """Route one token vector to its handler; never raises."""
    command = tokens[0]
    if command == "INIT":
        return mutations.cmd_init(store, tokens)
    if command == "ADD":
        return mutations.cmd_add(store, tokens)
    if command == "PLACE":
        return mutations.cmd_place(store, tokens)
    if command == "TURN":
        return mutations.cmd_turn(store, tokens)
    if command == "REMOVE":
        return mutations.cmd_remove(store, tokens)
    if command == "UNDO":
        return history.cmd_undo(store, tokens)
    if command == "FIT":
        return ranking.cmd_fit(store, tokens)
    if command == "EVAL":
        return analytics.cmd_eval(store, tokens)
    if command == "LIST":
        return query.cmd_list(store, tokens)
    if command == "QUERY":
        return query.cmd_query(store, tokens)
    if command == "RANK":
        return ranking.cmd_rank(store, tokens)
    if command == "STATS":
        return analytics.cmd_stats(store, tokens)
    return ["ERR UNKNOWN"]


def main():
    store = Store()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for output in dispatch(store, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
