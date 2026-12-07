"""Command router and stdin -> stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import query
import ranking
import store
from parser import Request, tokenize


def dispatch(state, hist, req, command):
    if command == "CREATE":
        return mutations.create_scale(state, hist, req)
    if command == "ADD":
        return mutations.add_degree(state, hist, req)
    if command == "SET":
        return mutations.set_degree(state, hist, req)
    if command == "DEL":
        return mutations.delete_degree(state, hist, req)
    if command == "RANGE":
        return mutations.set_range(state, hist, req)
    if command == "SHOW":
        return query.show_scale(state, req)
    if command == "LIST":
        return query.list_scales(state, req)
    if command == "TOP":
        return ranking.top_scales(state, req)
    if command == "STATS":
        return analytics.stats(state, req)
    if command == "UNDO":
        return history.undo_command(state, hist, req)
    return "ERR SYNTAX"


def run(stream):
    state = store.State()
    hist = history.History()
    for line in stream:
        tokens = tokenize(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            break
        req = Request(tokens)
        print(dispatch(state, hist, req, command))


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
