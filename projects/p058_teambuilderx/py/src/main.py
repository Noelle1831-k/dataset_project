"""TeamBuilderX stdin-to-stdout command loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize
from store import create_state
from history import create_history, cmd_undo
from mutations import (
    cmd_init,
    cmd_sign,
    cmd_train,
    cmd_release,
    cmd_match,
)
from query import cmd_query


def dispatch(state, history, tokens):
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "INIT":
        return cmd_init(state, history, args)
    if command == "SIGN":
        return cmd_sign(state, history, args)
    if command == "TRAIN":
        return cmd_train(state, history, args)
    if command == "RELEASE":
        return cmd_release(state, history, args)
    if command == "MATCH":
        return cmd_match(state, history, args)
    if command == "QUERY":
        return cmd_query(state, args)
    if command == "UNDO":
        if len(args) != 1:
            return "ERR SYNTAX"
        return cmd_undo(state, history, args[0])
    return "ERR SYNTAX"


def main():
    state = create_state()
    history = create_history()
    for raw_line in sys.stdin:
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        print(dispatch(state, history, tokens))


if __name__ == "__main__":
    main()
