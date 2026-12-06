"""Traffic Optimizer stdin/stdout dispatcher."""

import sys

from analytics import cmd_stats
from history import History
from mutations import apply_undo, cmd_add, cmd_del, cmd_update
from parser import parse_line
from query import cmd_list
from ranking import cmd_alt, cmd_route
from store import Store


def dispatch(store, history, command, args):
    if command == "ADD":
        return cmd_add(store, history, args)
    if command == "UPDATE":
        return cmd_update(store, history, args)
    if command == "DEL":
        return cmd_del(store, history, args)
    if command == "ROUTE":
        return cmd_route(store, args)
    if command == "ALT":
        return cmd_alt(store, args)
    if command == "LIST":
        return cmd_list(store, args)
    if command == "STATS":
        return cmd_stats(store, args)
    if command == "UNDO":
        if args:
            return "ERR ARGS"
        return apply_undo(store, history)
    return "ERR CMD"


def main():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        parsed = parse_line(raw_line)
        if parsed is None:
            continue
        command, args = parsed
        if command == "QUIT":
            if args:
                print("ERR ARGS")
                continue
            break
        try:
            answer = dispatch(store, history, command, args)
        except Exception:
            answer = "ERR INTERNAL"
        print(answer)
    return 0


if __name__ == "__main__":
    sys.exit(main())
