"""Stdin protocol dispatcher: one result line per command, exit code 0."""

import sys

from parser import split_tokens, parse_int, MAX_HISTORY
from store import Store
from history import History
import mutations
import query
import ranking
import analytics


def cmd_undo(store, history, tokens):
    if len(tokens) > 2:
        return "ERR ARG"
    steps = 1
    if len(tokens) == 2:
        parsed, value = parse_int(tokens[1])
        if not parsed:
            return "ERR ARG"
        if value < 1 or value > MAX_HISTORY:
            return "ERR ARG"
        steps = value
    if history.depth() < steps:
        return "ERR UNDO"
    done = history.undo(steps, store)
    return "OK UNDO " + str(done)


def dispatch(store, history, tokens):
    verb = tokens[0].upper()
    if verb == "DEFINE":
        return mutations.cmd_define(store, history, tokens)
    if verb == "UPDATE":
        return mutations.cmd_update(store, history, tokens)
    if verb == "DELETE":
        return mutations.cmd_delete(store, history, tokens)
    if verb == "UNDO":
        return cmd_undo(store, history, tokens)
    if verb == "NOTES":
        return query.cmd_notes(store, tokens)
    if verb == "RANK":
        return ranking.cmd_rank(store, tokens)
    if verb == "STATS":
        return analytics.cmd_stats(store, tokens)
    return "ERR CMD"


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = split_tokens(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        print(dispatch(store, history, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
