"""Stdin-to-stdout command loop for Wild West Shootout."""

import sys

from analytics import stats_line
from history import History
from mutations import add, shoot, train
from parser import bounded, parse_mode, parse_role, tokens
from ranking import render
from store import Game


def do_init(game, hist, args):
    if len(args) != 2:
        return "ERR ARGS"
    capacity = bounded(args[0], 1, 64)
    mode = parse_mode(args[1])
    if capacity is None or mode is None:
        return "ERR DOMAIN"
    game.reset(capacity, mode)
    hist.clear()
    return "OK INIT " + str(capacity) + " " + mode


def do_rank(game, args):
    if not game.active:
        return "ERR NO_INIT"
    if len(args) != 1 and len(args) != 2:
        return "ERR ARGS"
    limit = bounded(args[0], 1, 64)
    if limit is None:
        return "ERR DOMAIN"
    role = None
    if len(args) == 2:
        role = parse_role(args[1])
        if role is None:
            return "ERR DOMAIN"
    return render(game, limit, role)


def dispatch(game, hist, parts):
    command = parts[0]
    args = parts[1:]
    if command == "INIT":
        return do_init(game, hist, args)
    if command == "ADD":
        return add(game, hist, args)
    if command == "TRAIN":
        return train(game, hist, args)
    if command == "SHOOT":
        return shoot(game, hist, args)
    if command == "UNDO":
        if not game.active:
            return "ERR NO_INIT"
        if len(args) != 0:
            return "ERR ARGS"
        label = hist.undo(game)
        return "ERR UNDO_EMPTY" if label is None else "OK UNDO " + label
    if command == "RANK":
        return do_rank(game, args)
    if command == "STATS":
        if not game.active:
            return "ERR NO_INIT"
        if len(args) != 0:
            return "ERR ARGS"
        return stats_line(game)
    return "ERR UNKNOWN"


def main():
    game = Game()
    hist = History()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parts = tokens(line)
        if parts[0] == "QUIT":
            break
        print(dispatch(game, hist, parts))
    return 0


if __name__ == "__main__":
    sys.exit(main())
