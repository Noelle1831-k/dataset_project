"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import apply_stats
from history import undo
from mutations import (apply_align, apply_define, apply_grid, apply_move,
                       apply_resize)
from parser import command_name, tokenize
from query import apply_export, apply_select
from ranking import apply_top
from store import new_state

QUIT_WORDS = ("QUIT", "EXIT")


def dispatch(state, tokens):
    name = command_name(tokens)
    if name == "DEFINE":
        return apply_define(state, tokens)
    if name == "MOVE":
        return apply_move(state, tokens)
    if name == "RESIZE":
        return apply_resize(state, tokens)
    if name == "ALIGN":
        return apply_align(state, tokens)
    if name == "SELECT":
        return apply_select(state, tokens)
    if name == "TOP":
        return apply_top(state, tokens)
    if name == "GRID":
        return apply_grid(state, tokens)
    if name == "STATS":
        return apply_stats(state, tokens)
    if name == "EXPORT":
        return apply_export(state, tokens)
    if name == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        reverted = undo(state)
        if reverted is None:
            return ["ERR EMPTY"]
        return ["OK UNDO " + reverted]
    return ["ERR UNKNOWN"]


def run_stream(lines, out):
    state = new_state()
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if command_name(tokens) in QUIT_WORDS:
            break
        for line in dispatch(state, tokens):
            out.write(line + "\n")
    out.flush()
    return 0


def main():
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
