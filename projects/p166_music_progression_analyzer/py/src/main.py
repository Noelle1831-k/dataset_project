"""Stdin-to-stdout command router for the progression analyzer."""

import sys

from analytics import analyze_all, analyze_track
from history import History, execute_undo
from mutations import execute_append, execute_del, execute_load, execute_set
from parser import parse_int, tokenize, valid_id
from ranking import execute_rank
from store import Store


def dispatch(store, hist, tokens):
    """Route one tokenised command to its handler and return output lines."""
    command = tokens[0]
    args = tokens[1:]
    if command == "LOAD":
        return execute_load(store, hist, args)
    if command == "APPEND":
        return execute_append(store, hist, args)
    if command == "SET":
        return execute_set(store, hist, args)
    if command == "DEL":
        return execute_del(store, hist, args)
    if command == "UNDO":
        return execute_undo(store, hist, args)
    if command == "ANALYZE":
        return _analyze(store, args)
    if command == "RANK":
        return _rank(store, args)
    return ["ERR SYNTAX"]


def _analyze(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    target = args[0]
    if target == "ALL":
        return analyze_all(store)
    if not valid_id(target):
        return ["ERR ID"]
    track = store.get(target)
    if track is None:
        return ["ERR ID"]
    return analyze_track(track)


def _rank(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    k = parse_int(args[0])
    if k is None:
        return ["ERR ARG"]
    return execute_rank(store, k)


def main():
    store = Store()
    hist = History()
    for raw in sys.stdin:
        line = raw.rstrip("\n").rstrip("\r")
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            for out in dispatch(store, hist, tokens):
                print(out)
        except (ValueError, IndexError, KeyError):
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    sys.exit(main())
