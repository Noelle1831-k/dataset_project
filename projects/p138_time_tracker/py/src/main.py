"""CLI entry point: dispatch stdin lines to mutation, query and report handlers."""

import sys

from analytics import run_stats
from history import History
from mutations import add_alarm, create_task, delete_task, start_timer, stop_timer
from parser import tokenize
from query import run_query
from ranking import run_rank
from store import Store

MUTATIONS = {
    "TASK": create_task,
    "DEL": delete_task,
    "START": start_timer,
    "STOP": stop_timer,
    "ALARM": add_alarm,
}

REPORTS = {
    "QUERY": run_query,
    "RANK": run_rank,
    "STATS": run_stats,
}


def dispatch(store, history, command, args):
    handler = MUTATIONS.get(command)
    if handler is not None:
        snapshot = store.snapshot()
        ok, line = handler(store, args)
        if ok:
            history.push(snapshot)
        return (ok, line)
    report = REPORTS.get(command)
    if report is not None:
        return report(store, args)
    return (False, "ERR CMD")


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = tokens[0]
        args = tokens[1:]
        if command == "QUIT":
            break
        if command == "UNDO":
            ok, line = history.undo(store)
        else:
            ok, line = dispatch(store, history, command, args)
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
