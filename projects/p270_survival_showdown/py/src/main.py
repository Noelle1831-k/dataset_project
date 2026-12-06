#!/usr/bin/env python3
"""Survival Showdown command router and stdin/stdout execution loop."""

import sys

from analytics import cmd_stats
from history import History, undo_line
from mutations import cmd_attack, cmd_init, cmd_spawn, cmd_tick
from parser import CmdError, is_known_verb, split_command
from query import cmd_list
from store import GameState

MUTATORS = {"SPAWN": cmd_spawn, "ATTACK": cmd_attack, "TICK": cmd_tick}


def dispatch(state, history, verb, args):
    """Execute one parsed command and return its lines plus the live state."""
    if verb == "INIT":
        history.clear()
        return cmd_init(state, args), state
    if verb == "UNDO":
        restored = history.undo(state)
        return [undo_line(restored)], restored
    if verb == "LIST":
        return cmd_list(state, args), state
    if verb == "STATS":
        return cmd_stats(state, args), state
    runner = MUTATORS.get(verb)
    if runner is None:
        raise CmdError("CMD")
    history.record(state)
    try:
        return runner(state, args), state
    except CmdError:
        history.drop_last()
        raise


def run(stream):
    """Drain the protocol stream, printing exactly one block per command."""
    state = GameState()
    history = History()
    for raw in stream:
        verb, args = split_command(raw)
        if verb == "":
            continue
        if verb == "QUIT":
            break
        if not is_known_verb(verb):
            print("ERR CMD")
            continue
        try:
            lines, state = dispatch(state, history, verb, args)
        except CmdError as err:
            print("ERR " + err.code)
            continue
        for line in lines:
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
