"""Command router and stdin -> stdout execution loop."""
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize, parse_int, in_range
from store import Store
from history import History
from mutations import add_strategy, move_strategy, delete_strategy
from query import run_query
from analytics import format_eval, format_state, format_stats


def handle_init(store, hist, argv):
    if len(argv) != 2:
        return ["ERR ARG"]
    lanes = parse_int(argv[0])
    capacity = parse_int(argv[1])
    if not in_range(lanes, 1, 8):
        return ["ERR ARG"]
    if not in_range(capacity, 1, 4096):
        return ["ERR ARG"]
    store.reset(lanes, capacity)
    hist.clear()
    return ["OK INIT %d %d" % (lanes, capacity)]


def handle_undo(store, hist, argv):
    if len(argv) != 1:
        return ["ERR ARG"]
    steps = parse_int(argv[0])
    if not in_range(steps, 1, 64):
        return ["ERR ARG"]
    applied = hist.undo(steps, store)
    return ["OK UNDO %d" % applied]


def handle_single(store, hist, cmd, argv):
    if cmd == "ADD":
        return [add_strategy(store, hist, argv)]
    if cmd == "MOVE":
        return [move_strategy(store, hist, argv)]
    if cmd == "DEL":
        return [delete_strategy(store, hist, argv)]
    if cmd == "UNDO":
        return handle_undo(store, hist, argv)
    if cmd == "INIT":
        return handle_init(store, hist, argv)
    if cmd == "QUERY":
        return run_query(store, argv)
    return None


def dispatch(store, hist, cmd, argv):
    if cmd == "STATS":
        if argv:
            return ["ERR ARG"]
        return [format_stats(store)]
    if cmd in ("EVAL", "STATE"):
        if len(argv) != 1:
            return ["ERR ARG"]
        sid = parse_int(argv[0])
        strat = store.get(sid) if sid is not None else None
        if strat is None:
            return ["ERR NO_ID"]
        prime = format_eval(strat) if cmd == "EVAL" else format_state(strat)
        return [prime]
    handled = handle_single(store, hist, cmd, argv)
    if handled is not None:
        return handled
    return ["ERR CMD"]


def main():
    store = Store()
    hist = History()
    buffer = sys.stdin.read()
    lines = buffer.split("\n")
    for raw in lines:
        parts = tokenize(raw)
        if not parts:
            continue
        if parts[0].upper() == "QUIT":
            print("BYE")
            return 0
        cmd = parts[0].upper()
        argv = parts[1:]
        try:
            out = dispatch(store, hist, cmd, argv)
        except Exception:
            out = ["ERR ARG"]
        for row in out:
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
