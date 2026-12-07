"""Command router and stdin-to-stdout execution loop."""

import sys

from analytics import build_stats
from history import UndoStack, undo
from mutations import advance, deploy, fire, initialize
from parser import command_name, tokenize
from query import query
from store import Game

MUTATING = {"DEPLOY", "FIRE", "ADVANCE"}


def run_line(game, stack, line):
    tokens = tokenize(line)
    if not tokens:
        return ""
    command = command_name(tokens)
    if command == "QUIT":
        if len(tokens) != 1:
            return "ERR ARG"
        return None
    if command == "INIT":
        result = initialize(game, tokens)
        if result.startswith("OK "):
            stack.clear()
        return result
    if not game.initialized:
        return "ERR NOINIT"
    if command in MUTATING:
        before = stack.capture(game)
        if command == "DEPLOY":
            result = deploy(game, tokens)
        elif command == "FIRE":
            result = fire(game, tokens)
        else:
            result = advance(game, tokens)
        if result.startswith("OK "):
            stack.push(before)
        return result
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR ARG"
        return undo(game, stack)
    if command == "QUERY":
        return query(game, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR ARG"
        return build_stats(game)
    return "ERR CMD"


def main():
    game = Game()
    stack = UndoStack(32)
    for line in sys.stdin:
        output = run_line(game, stack, line)
        if output is None:
            break
        if output:
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
