"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import AppError, fail, tokenize
from store import Store
from history import History
from mutations import apply_add, apply_update, apply_delete, apply_undo
from query import get_one, list_records
from ranking import apply_rank
from analytics import apply_stats


def dispatch(store, history, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        return apply_add(store, history, tokens)
    if cmd == "UPDATE":
        return apply_update(store, history, tokens)
    if cmd == "DEL":
        return apply_delete(store, history, tokens)
    if cmd == "UNDO":
        if len(tokens) != 1:
            fail("SYNTAX")
        return apply_undo(store, history)
    if cmd == "GET":
        return get_one(store, tokens)
    if cmd == "LIST":
        return list_records(store, tokens)
    if cmd == "RANK":
        return apply_rank(store, tokens)
    if cmd == "STATS":
        return apply_stats(store, tokens)
    fail("SYNTAX")


def run(stream):
    store = Store()
    history = History()
    for line in stream:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            lines = dispatch(store, history, tokens)
        except AppError as err:
            print("ERR " + err.code)
            continue
        for text in lines:
            print(text)
    return 0


def main():
    code = run(sys.stdin)
    sys.exit(code)


if __name__ == "__main__":
    main()
