"""Command router and stdin to stdout execution loop."""

import sys

from parser import tokenize
from store import Store
from history import UndoLog
from mutations import do_load, do_cue, do_shift, do_drift, do_drop
from query import do_query
from ranking import do_top, best_track
from analytics import do_stats, total_timeline


def dispatch(store, log, parts):
    command = parts[0]
    args = parts[1:]
    if command == "LOAD":
        return [do_load(store, log, args)]
    if command == "CUE":
        return [do_cue(store, log, args)]
    if command == "SHIFT":
        return [do_shift(store, log, args)]
    if command == "DRIFT":
        return [do_drift(store, log, args)]
    if command == "QUERY":
        return do_query(store, args)
    if command == "STATS":
        return do_stats(store, args)
    if command == "TOP":
        return do_top(store, args)
    if command == "DROP":
        return [do_drop(store, log, args)]
    if command == "UNDO":
        if args:
            return ["ERR ARGS"]
        return [log.undo(store)]
    if command == "INFO":
        best = best_track(store)
        if best is None:
            return ["INFO 0 0 0"]
        return ["INFO " + str(store.active_count()) + " " + str(total_timeline(store))]
    return ["ERR CMD"]


def main():
    store = Store()
    log = UndoLog()
    for raw in sys.stdin:
        parts = tokenize(raw)
        if parts is None:
            continue
        if not parts:
            continue
        if parts[0] == "QUIT":
            break
        if parts[0] == "EOF":
            break
        for line in dispatch(store, log, parts):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
