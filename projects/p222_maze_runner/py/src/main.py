"""Command router and stdin -> stdout execution loop."""

import sys

from parser import split_line
from store import Game
from history import History
import mutations
import query
import ranking
import analytics


def handle(game, history, line):
    tokens = split_line(line)
    if len(tokens) == 0:
        return None
    verb = tokens[0]
    args = tokens[1:]
    if verb == "QUIT":
        return "QUIT"
    if verb == "INIT":
        return mutations.cmd_init(game, history, args)
    if not game.inited:
        return "ERR STATE"
    if verb == "SET":
        return mutations.cmd_set(game, args)
    if verb == "MOVE":
        return mutations.cmd_move(game, history, args)
    if verb == "NEXT":
        return mutations.cmd_next(game, history, args)
    if verb == "UNDO":
        if len(args) != 0:
            return "ERR ARGS"
        result = history.undo(game)
        if result is None:
            return "ERR STATE"
        return result
    if verb == "STATE":
        return query.cmd_state(game, args)
    if verb == "PATH":
        return query.cmd_path(game, args)
    if verb == "NEAREST":
        return ranking.cmd_nearest(game, args)
    if verb == "STATS":
        return analytics.cmd_stats(game, args)
    return "ERR UNKNOWN"


def run_stream(stream):
    game = Game()
    history = History()
    for raw in stream:
        result = handle(game, history, raw)
        if result == "QUIT":
            return 0
        if result is not None:
            print(result)
    return 0


def main():
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
