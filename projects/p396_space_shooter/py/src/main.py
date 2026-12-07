"""CLI dispatcher and stdin-to-stdout execution loop."""

import sys

from analytics import handle_stats
from history import History, handle_undo
from mutations import handle_fire, handle_init, handle_move, handle_spawn
from mutations import handle_upgrade
from parser import err, split_tokens
from query import handle_list, handle_state
from ranking import handle_rank
from store import Game

NEED_INIT = ("SPAWN", "MOVE", "FIRE", "UPGRADE", "UNDO", "LIST", "RANK",
             "STATS", "STATE")


def dispatch(game, history, tokens):
    cmd = tokens[0]
    if cmd == "INIT":
        return handle_init(game, history, tokens)
    if game.initialized is False and cmd in NEED_INIT:
        return [err("STATE")]
    if cmd == "SPAWN":
        return handle_spawn(game, history, tokens)
    if cmd == "MOVE":
        return handle_move(game, history, tokens)
    if cmd == "FIRE":
        return handle_fire(game, history, tokens)
    if cmd == "UPGRADE":
        return handle_upgrade(game, history, tokens)
    if cmd == "UNDO":
        return handle_undo(game, history, tokens)
    if cmd == "LIST":
        return handle_list(game, tokens)
    if cmd == "RANK":
        return handle_rank(game, tokens)
    if cmd == "STATS":
        return handle_stats(game, tokens)
    if cmd == "STATE":
        return handle_state(game, history, tokens)
    return [err("CMD")]


def main():
    game = Game()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = split_tokens(line)
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print(err("ARGS"))
            continue
        for text in dispatch(game, history, tokens):
            print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
