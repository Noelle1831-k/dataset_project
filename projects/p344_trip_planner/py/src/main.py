"""stdin/stdout command router for the trip planner."""

import sys

from analytics import stats_report
from history import History
from mutations import add_route, delete_route, update_route
from parser import split_line
from query import list_routes, plan_trip
from ranking import rank_routes
from store import Store


def dispatch(tokens, store, history):
    command = tokens[0].upper()
    if command == "ADD":
        return add_route(store, history, tokens)
    if command == "UPDATE":
        return update_route(store, history, tokens)
    if command == "DEL":
        return delete_route(store, history, tokens)
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return history.undo(store)
    if command == "LIST":
        return list_routes(store, tokens)
    if command == "PLAN":
        return plan_trip(store, tokens)
    if command == "RANK":
        return rank_routes(store, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return stats_report(store)
    return ["ERR UNKNOWN"]


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        tokens = split_line(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for output in dispatch(tokens, store, history):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
