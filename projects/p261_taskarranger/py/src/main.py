"""stdin -> stdout command dispatcher for the TaskArranger engine."""

import sys

from analytics import render_stats
from history import History
from mutations import do_add, do_delete, do_schedule, do_update
from parser import tokenize
from query import render_list
from ranking import render_top
from store import Store

MUTATORS = {"ADD": do_add, "UPD": do_update, "DEL": do_delete, "SCHED": do_schedule}


def success_line(store, verb, args):
    if verb == "SCHED":
        task = store.find(args[0])
        return "OK SCHED %s %d" % (args[0], task.start)
    return "OK %s %s" % (verb, args[0])


def dispatch(store, history, tokens):
    """Return the output lines produced by one non-empty command line."""
    verb = tokens[0]
    args = tokens[1:]
    if verb in MUTATORS:
        before = store.snapshot()
        error = MUTATORS[verb](store, args)
        if error is not None:
            return ["ERR " + error]
        history.record(before)
        return [success_line(store, verb, args)]
    if verb == "LIST":
        return render_list(store, args)
    if verb == "TOP":
        return render_top(store, args)
    if verb == "STATS":
        return ["ERR ARGS"] if args else render_stats(store)
    if verb == "UNDO":
        if args:
            return ["ERR ARGS"]
        return ["OK UNDO"] if history.undo(store) else ["ERR EMPTY"]
    return ["ERR CMD"]


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, history, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
