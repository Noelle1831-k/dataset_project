"""stdin-to-stdout command loop and REPORT subcommand router."""

import sys

from analytics import report_stats
from history import History, cmd_undo
from mutations import cmd_add, cmd_day, cmd_del, cmd_init, cmd_log
from parser import tokenize
from query import report_all, report_done, report_due, report_open
from query import report_overdue, report_task
from ranking import report_top
from store import Store


def report_dispatch(store, tokens):
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    mode = tokens[1].lower()
    rest = tokens[2:]
    if mode == "all" and len(rest) == 0:
        return report_all(store)
    if mode == "open" and len(rest) == 0:
        return report_open(store)
    if mode == "done" and len(rest) == 0:
        return report_done(store)
    if mode == "overdue" and len(rest) == 0:
        return report_overdue(store)
    if mode == "stats" and len(rest) == 0:
        return report_stats(store)
    if mode == "due":
        return report_due(store, rest)
    if mode == "task":
        return report_task(store, rest)
    if mode == "top":
        return report_top(store, rest)
    return ["ERR SYNTAX"]


def handle(store, history, tokens, ready):
    command = tokens[0].upper()
    if command == "INIT":
        return cmd_init(store, history, tokens), True
    if not ready:
        return "ERR NO_INIT", False
    if command == "ADD":
        return cmd_add(store, history, tokens), True
    if command == "LOG":
        return cmd_log(store, history, tokens), True
    if command == "DEL":
        return cmd_del(store, history, tokens), True
    if command == "DAY":
        return cmd_day(store, history, tokens), True
    if command == "UNDO":
        return cmd_undo(store, history, tokens), True
    if command == "REPORT":
        return report_dispatch(store, tokens), True
    return "ERR UNKNOWN", True


def emit(result):
    if isinstance(result, list):
        for line in result:
            print(line)
    else:
        print(result)


def main():
    store = Store()
    history = History()
    ready = False
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            return 0
        result, ready = handle(store, history, tokens, ready)
        emit(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
