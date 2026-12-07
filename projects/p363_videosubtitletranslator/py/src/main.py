"""Line-protocol dispatcher for the subtitle translation workspace."""

import sys

from analytics import stats
from history import undo_command
from mutations import add_cue, delete_cue, new_project, set_translation
from parser import tokenize
from query import view
from store import Store


def dispatch(store, tokens):
    command = tokens[0].upper()
    if command == "NEW":
        return new_project(store, tokens)
    if command == "CUE":
        return add_cue(store, tokens)
    if command == "TR":
        return set_translation(store, tokens)
    if command == "DEL":
        return delete_cue(store, tokens)
    if command == "VIEW":
        return view(store, tokens)
    if command == "STATS":
        return stats(store, tokens)
    if command == "UNDO":
        return undo_command(store, tokens)
    return ["ERR SYNTAX"]


def run():
    store = Store()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        for out in dispatch(store, tokens):
            print(out)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
