"""Turbo Rally command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize
from store import Store
from history import History, do_undo
from mutations import do_init, do_add, do_del, do_run, ERR_CMD
from query import do_query
from ranking import do_rank
from analytics import do_stats

MUTATORS = ("INIT", "ADD", "DEL", "RUN")


def dispatch(store, history, tokens):
    """Route one tokenised command to its handler."""
    cmd = tokens[0]
    if cmd == "INIT":
        return do_init(store, tokens)
    if cmd == "ADD":
        return do_add(store, tokens)
    if cmd == "DEL":
        return do_del(store, tokens)
    if cmd == "RUN":
        return do_run(store, tokens)
    if cmd == "UNDO":
        return do_undo(store, history, tokens)
    if cmd == "QUERY":
        return do_query(store, tokens)
    if cmd == "RANK":
        return do_rank(store, tokens)
    if cmd == "STATS":
        return do_stats(store, tokens)
    return ([ERR_CMD], False)


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        mutating = tokens[0] in MUTATORS
        if mutating:
            history.push(store)
        lines, changed = dispatch(store, history, tokens)
        if mutating and not changed:
            history.drop()
        for text in lines:
            print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
