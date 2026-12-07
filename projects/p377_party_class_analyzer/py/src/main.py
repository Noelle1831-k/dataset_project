"""Command router and stdin/stdout execution loop."""

import sys

from analytics import evaluate, stats
from history import History
from mutations import add_class, drop, pick, update_class
from parser import parse_int, tokenize, valid_role
from query import query_role
from ranking import rank
from store import Store

DEFAULT_CAP = 4


def handle_init(store, history, args):
    if len(args) > 1:
        return "ERR SYNTAX"
    cap = DEFAULT_CAP
    if len(args) == 1:
        value = parse_int(args[0])
        if value is None:
            return "ERR ARG"
        if value < 1 or value > 12:
            return "ERR RANGE"
        cap = value
    store.reset(cap)
    history.clear()
    return "OK INIT cap=%d" % cap


def dispatch(store, history, line):
    tokens = tokenize(line)
    if tokens is None:
        return None
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "QUIT":
        return "QUIT"
    if command == "INIT":
        return handle_init(store, history, args)
    if command == "ADDCLASS":
        return add_class(store, args)
    if command == "UPDATE":
        return update_class(store, history, args)
    if command == "PICK":
        return pick(store, history, args)
    if command == "DROP":
        return drop(store, history, args)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR SYNTAX"
        return history.undo(store)
    if command == "EVAL":
        if len(args) != 0:
            return "ERR SYNTAX"
        return evaluate(store)
    if command == "QUERY":
        if len(args) != 1:
            return "ERR SYNTAX"
        role = valid_role(args[0])
        if role is None:
            return "ERR ROLE"
        return "\n".join(query_role(store, role))
    if command == "RANK":
        if len(args) != 1:
            return "ERR SYNTAX"
        k = parse_int(args[0])
        if k is None:
            return "ERR ARG"
        if k < 1:
            return "ERR RANGE"
        return "\n".join(rank(store, k))
    if command == "STATS":
        if len(args) != 0:
            return "ERR SYNTAX"
        return stats(store)
    return "ERR UNKNOWN"


def run_stream(store, history, source):
    for raw in source:
        result = dispatch(store, history, raw)
        if result is None:
            continue
        if result == "QUIT":
            break
        print(result)
    return 0


def main():
    return run_stream(Store(DEFAULT_CAP), History(), sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
