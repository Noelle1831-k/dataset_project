"""Command router and stdin-to-stdout loop."""

import sys

from analytics import cmd_stats
from history import cmd_undo
from mutations import cmd_car, cmd_drift, cmd_init, cmd_select
from parser import tokenize
from query import cmd_query
from store import Store


def dispatch(tokens, store):
    command = tokens[0]
    if command == "INIT":
        return cmd_init(tokens, store)
    if command == "CAR":
        return cmd_car(tokens, store)
    if command == "SELECT":
        return cmd_select(tokens, store)
    if command == "DRIFT":
        return cmd_drift(tokens, store)
    if command == "UNDO":
        return cmd_undo(tokens, store)
    if command == "QUERY":
        return cmd_query(tokens, store)
    if command == "STATS":
        return cmd_stats(tokens, store)
    return "ERR UNKNOWN_CMD"


def run():
    store = Store()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        result = dispatch(tokens, store)
        if isinstance(result, list):
            for output in result:
                print(output)
        else:
            print(result)


if __name__ == "__main__":
    run()
