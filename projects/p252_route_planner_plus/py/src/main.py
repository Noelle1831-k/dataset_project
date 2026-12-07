"""Route Planner Plus command router and stdin/stdout execution loop."""

import sys

import analytics
import history as history_mod
import mutations
import query
import ranking
from parser import mode_ok, parse_bounded
from store import RouteStore


def invalid_args(tokens, expected):
    return len(tokens) - 1 != expected


def dispatch(store, undo, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADDROUTE":
        ok, message = mutations.add_route(store, undo, args)
    elif command == "UPDROUTE":
        ok, message = mutations.update_route(store, undo, args)
    elif command == "DELROUTE":
        ok, message = mutations.delete_route(store, undo, args)
    elif command == "LIST":
        if invalid_args(tokens, 2):
            return ["ERR SYNTAX"]
        mode, maximum = args[0].upper(), args[1]
        if not mode_ok(mode):
            return ["ERR MODE"]
        ok, limit, error = parse_bounded(maximum, 0, 1000000000)
        if not ok:
            return ["ERR " + error]
        return [query.format_route(r) for r in query.select_routes(store, mode, limit)]
    elif command == "RANK":
        if invalid_args(tokens, 2):
            return ["ERR SYNTAX"]
        mode, raw_limit = args[0].upper(), args[1]
        if not mode_ok(mode):
            return ["ERR MODE"]
        ok, limit, error = parse_bounded(raw_limit, 1, 100)
        if not ok:
            return ["ERR " + error]
        lines = []
        for index, route in enumerate(ranking.top_routes(store, mode, limit), 1):
            score = ranking.compute_score(route)
            lines.append("RANK " + str(index) + " " + route["id"] + " " + str(score))
        return lines
    elif command == "STATS":
        if invalid_args(tokens, 1):
            return ["ERR SYNTAX"]
        mode = args[0].upper()
        if not mode_ok(mode):
            return ["ERR MODE"]
        return [analytics.stats_line(store, mode)]
    elif command == "UNDO":
        if args:
            return ["ERR SYNTAX"]
        ok, message = history_mod.undo_command(undo, store)
    else:
        return ["ERR CMD"]
    return [message]


def main():
    store = RouteStore()
    undo = history_mod.History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = line.split()
        if tokens[0].upper() == "QUIT":
            break
        for output in dispatch(store, undo, tokens):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
