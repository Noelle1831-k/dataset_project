"""Command router and stdin to stdout execution loop."""

import sys

from parser import tokenize, command_of
from store import Store
from history import History, do_undo
from mutations import do_create, do_add, do_update, do_delete
from query import do_list
from ranking import do_rank
from analytics import do_summary, do_groups

QUIT_SIGNAL = "__QUIT__"


def dispatch(store, history, tokens):
    """Run one tokenized command and return its output block."""
    command = command_of(tokens)
    if command == "":
        return None
    if command == "QUIT":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return QUIT_SIGNAL
    if command == "CREATE":
        return do_create(store, tokens)
    if command == "ADD":
        return do_add(store, tokens, history)
    if command == "UPDATE":
        return do_update(store, tokens, history)
    if command == "DEL":
        return do_delete(store, tokens, history)
    if command == "UNDO":
        return do_undo(store, tokens, history)
    if command == "LIST":
        return do_list(store, tokens)
    if command == "RANK":
        return do_rank(store, tokens)
    if command == "SUMMARY":
        return do_summary(store, tokens)
    if command == "GROUPS":
        return do_groups(store, tokens)
    return "ERR SYNTAX"


def run_stream(stream):
    """Consume protocol lines until EOF or QUIT, printing reply blocks."""
    store = Store()
    history = History()
    for raw in stream:
        tokens = tokenize(raw)
        output = dispatch(store, history, tokens)
        if output == QUIT_SIGNAL:
            break
        if output:
            print(output)
    return 0


def main():
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
