"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, err, parse_slice_args
from store import Store
from history import History
from mutations import cmd_add, cmd_import, cmd_set, cmd_del, cmd_move
from query import cmd_query, cmd_list
from ranking import cmd_rank
from analytics import cmd_stats
import analytics


def dispatch(store, hist, parts):
    verb = parts[0]
    args = parts[1:]
    if verb == "ADD":
        return cmd_add(store, hist, args)
    if verb == "IMPORT":
        return cmd_import(store, hist, args)
    if verb == "SET":
        return cmd_set(store, hist, args)
    if verb == "DEL":
        return cmd_del(store, hist, args)
    if verb == "MOVE":
        return cmd_move(store, hist, args)
    if verb == "QUERY":
        return cmd_query(store, args)
    if verb == "RANK":
        return cmd_rank(store, args)
    if verb == "STATS":
        if args:
            return err("ARGS")
        return analytics.cmd_stats(store)
    if verb == "UNDO":
        if args:
            return err("ARGS")
        return hist.undo(store)
    if verb == "LIST":
        parsed = parse_slice_args(args)
        if isinstance(parsed, str):
            return err(parsed)
        start, count = parsed
        return cmd_list(store, start, count)
    return err("UNKNOWN")


def run_stream(stream, out):
    store = Store()
    hist = History()
    for line in stream:
        parts = tokenize(line)
        if not parts:
            continue
        if parts[0] == "QUIT":
            break
        out.append(dispatch(store, hist, parts))
    return store, hist


def main(argv=None):
    lines = []
    run_stream(sys.stdin, lines)
    for line in lines:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
