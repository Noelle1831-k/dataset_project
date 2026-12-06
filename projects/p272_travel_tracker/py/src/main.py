"""Command router and stdin -> stdout execution loop."""

import sys

from store import Store
from history import History
from parser import tokenize, validate_add
from mutations import apply_add, route_update, route_delete
from query import parse_filter, render_list
from ranking import render_rank
from analytics import render_stats, render_plan


def execute(store, history, tokens):
    """Dispatch one command; returns (lines, should_quit)."""
    verb = tokens[0].upper()
    argv = tokens[1:]
    if verb == "QUIT":
        return [], True
    if verb == "ADD":
        trip, error = validate_add(argv)
        if error is not None:
            return [error], False
        error = apply_add(store, history, trip)
        if error is not None:
            return [error], False
        return ["OK ADD {0}".format(trip["id"])], False
    if verb == "UPDATE":
        error = route_update(store, history, argv)
        if error is not None:
            return [error], False
        return ["OK UPDATE {0}".format(argv[0])], False
    if verb == "DEL":
        error = route_delete(store, history, argv)
        if error is not None:
            return [error], False
        return ["OK DEL {0}".format(argv[0])], False
    if verb == "UNDO":
        if len(argv) != 0:
            return ["ERR SYNTAX"], False
        tid, error = history.undo(store)
        if error is not None:
            return [error], False
        return ["OK UNDO {0}".format(tid)], False
    if verb == "LIST":
        mode, value, error = parse_filter(argv)
        if error is not None:
            return [error], False
        return render_list(store, mode, value), False
    if verb == "RANK":
        return render_rank(store, argv), False
    if verb == "STATS":
        if len(argv) != 0:
            return ["ERR SYNTAX"], False
        return render_stats(store), False
    if verb == "PLAN":
        return render_plan(store, argv), False
    return ["ERR SYNTAX"], False


def run(stream):
    store = Store()
    history = History()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        lines, should_quit = execute(store, history, tokens)
        for line in lines:
            print(line)
        if should_quit:
            break
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
