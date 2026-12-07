"""stdin/stdout command router for the Galactic Defender simulation."""

import sys

from history import create_history
from mutations import deploy, engage, move
from parser import command_args, command_name, parse_bounded, tokenize
from query import handle_query
from store import create_state

MUTATING = ("DEPLOY", "MOVE", "ENGAGE", "UNDO")
KNOWN = ("INIT", "DEPLOY", "MOVE", "ENGAGE", "UNDO", "QUERY", "QUIT")


def run_input():
    state = None
    history = create_history()
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        name = command_name(tokens)
        args = command_args(tokens)
        if name == "QUIT":
            print("BYE")
            return 0
        if name not in KNOWN:
            print("ERR BAD_SYNTAX")
            continue
        if name == "INIT":
            if len(args) != 1:
                print("ERR BAD_ARG")
                continue
            planets = parse_bounded(args[0], 1, 16)
            if planets is None:
                print("ERR BAD_ARG")
                continue
            state = create_state(planets)
            history = create_history()
            print("OK INIT %d %d" % (planets, state.capacity()))
            continue
        if state is None:
            print("ERR STATE")
            continue
        if name == "DEPLOY":
            print(deploy(state, history, args))
        elif name == "MOVE":
            print(move(state, history, args))
        elif name == "ENGAGE":
            print(engage(state, history, args))
        elif name == "UNDO":
            if len(args) != 1:
                print("ERR BAD_ARG")
                continue
            steps = parse_bounded(args[0], 1, 1000)
            if steps is None:
                print("ERR BAD_ARG")
                continue
            restored = history.undo(steps)
            if restored is None:
                print("ERR NO_HISTORY")
                continue
            state = restored
            print("OK UNDO %d" % steps)
        elif name == "QUERY":
            print(handle_query(state, args))
    return 0


if __name__ == "__main__":
    sys.exit(run_input())
