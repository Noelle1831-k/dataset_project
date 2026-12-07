"""Stdin-to-stdout command loop for the Warzone Sniper mission engine."""

import sys

from analytics import command_stats
from history import restore
from mutations import command_add, command_init, command_shot, command_update
from parser import parse_command, parse_int
from query import command_query
from store import create_state


def route(command, args, state, snapshots):
    """Dispatch one parsed command and return the lines to print."""
    if command == "INIT":
        return command_init(args, state, snapshots)
    if command == "ADD":
        return command_add(args, state, snapshots)
    if command == "UPDATE":
        return command_update(args, state, snapshots)
    if command == "SHOT":
        return command_shot(args, state, snapshots)
    if command == "UNDO":
        if len(args) != 1:
            return ["ERR ARGS"]
        steps = parse_int(args[0])
        if steps is None:
            return ["ERR ARGS"]
        if steps < 1:
            return ["ERR RANGE"]
        if not restore(snapshots, state, steps):
            return ["ERR HISTORY"]
        return ["OK UNDO %d score=%d ammo=%d alert=%d failed=%d" %
                (steps, state["score"], state["ammo"], state["alert"],
                 state["failed"])]
    if command == "QUERY":
        return command_query(args, state)
    if command == "STATS":
        return command_stats(args, state, snapshots)
    return ["ERR CMD"]


def run(stream):
    """Consume commands until QUIT or EOF and write one line per result."""
    state = create_state()
    snapshots = []
    for raw in stream:
        command, args = parse_command(raw)
        if command is None:
            continue
        if command == "QUIT":
            break
        lines = route(command, args, state, snapshots)
        for line in lines:
            print(line)
    return 0


def main():
    """Program entry point kept separate for testability."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
