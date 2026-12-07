"""stdin/stdout dispatcher for the symbolic photo-collage engine."""

import sys

from analytics import stats
from history import History
from mutations import place, remove, reset
from parser import tokenize
from query import show
from ranking import top
from store import Store


def dispatch(store, history, tokens):
    command = tokens[0]
    if command == "RESET":
        return reset(store, history, tokens)
    if command == "PLACE":
        return place(store, history, tokens)
    if command == "REMOVE":
        return remove(store, history, tokens)
    if command == "UNDO":
        if not store.has_canvas():
            return "ERR NO_CANVAS"
        if len(tokens) != 1:
            return "ERR ARG"
        return history.undo(store)
    if command == "SHOW":
        return show(store, tokens)
    if command == "TOP":
        return top(store, tokens)
    if command == "STATS":
        if not store.has_canvas():
            return "ERR NO_CANVAS"
        if len(tokens) != 1:
            return "ERR ARG"
        return stats(store)
    return "ERR UNKNOWN_COMMAND"


def run(stream):
    store = Store()
    history = History()
    for line in stream:
        tokens = tokenize(line)
        if not tokens:
            continue
        if len(tokens) == 1 and tokens[0] in ("QUIT", "EOF"):
            break
        result = dispatch(store, history, tokens)
        if result:
            print(result)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
