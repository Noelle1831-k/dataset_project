"""stdin -> stdout dispatcher for the Color Scheme Designer engine."""

import sys

from store import Store
from parser import split_line, parse_int, in_range
from mutations import add_item, set_item, del_item
from history import undo
from query import run_query, validate_range
from ranking import rank_items, validate_limit
from analytics import collect_stats

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"
ERR_UNKNOWN = "ERR UNKNOWN"


def dispatch(store, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADD":
        return add_item(store, args)
    if command == "SET":
        return set_item(store, args)
    if command == "DEL":
        return del_item(store, args)
    if command == "UNDO":
        if args:
            return [ERR_SYNTAX]
        return undo(store)
    if command == "QUERY":
        if len(args) < 2 or len(args) > 3:
            return [ERR_SYNTAX]
        lo = parse_int(args[0])
        hi = parse_int(args[1])
        min_sat = parse_int(args[2]) if len(args) == 3 else 0
        if min_sat is None:
            return [ERR_ARG]
        bounds = validate_range(lo, hi, min_sat)
        if bounds is None:
            return [ERR_ARG] if (lo is None or hi is None) else ["ERR RANGE"]
        return run_query(store, bounds[0], bounds[1], bounds[2])
    if command == "RANK":
        if len(args) != 1:
            return [ERR_SYNTAX]
        limit = validate_limit(args[0])
        if parse_int(args[0]) is None:
            return [ERR_ARG]
        if limit is None:
            return ["ERR RANGE"]
        return rank_items(store, limit)
    if command == "STATS":
        if args:
            return [ERR_SYNTAX]
        return collect_stats(store)
    return [ERR_UNKNOWN]


def run_stream(stream):
    store = Store()
    for raw in stream:
        tokens = split_line(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for line in dispatch(store, tokens):
            print(line)


def main():
    run_stream(sys.stdin)


if __name__ == "__main__":
    main()
