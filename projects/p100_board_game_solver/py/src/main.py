"""Command dispatcher and stdin -> stdout execution loop."""

import sys

from parser import command_of, tokenize
from store import new_state
from mutations import cmd_act, cmd_add, cmd_init, cmd_move, cmd_seed
from history import cmd_undo
from query import cmd_cells, cmd_query
from ranking import cmd_eval, cmd_rank
from analytics import cmd_stats

HANDLERS = {
    "INIT": cmd_init,
    "SEED": cmd_seed,
    "ADD": cmd_add,
    "MOVE": cmd_move,
    "ACT": cmd_act,
    "UNDO": cmd_undo,
    "QUERY": cmd_query,
    "CELLS": cmd_cells,
    "EVAL": cmd_eval,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
}


def dispatch(state, tokens):
    """Run one command, returning the list of output lines."""
    name = command_of(tokens)
    handler = HANDLERS.get(name)
    if handler is None:
        return ["ERR UNKNOWN"]
    return handler(state, tokens)


def run_stream(text, emit):
    state = new_state()
    halted = False
    for raw in text.splitlines():
        tokens = tokenize(raw)
        if not tokens:
            continue
        if command_of(tokens) == "QUIT":
            if len(tokens) != 1:
                emit("ERR SYNTAX")
            halted = True
            break
        for line in dispatch(state, tokens):
            emit(line)
    return halted


def main():
    text = sys.stdin.read()
    run_stream(text, print)
    return 0


if __name__ == "__main__":
    sys.exit(main())
