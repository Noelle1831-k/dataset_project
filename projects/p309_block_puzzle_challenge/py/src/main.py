"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import cmd_stats
from history import cmd_undo, take_snapshot
from mutations import cmd_init, cmd_offer, cmd_place
from parser import read_command
from query import cmd_cell, cmd_state
from ranking import cmd_scores
from store import new_state


def dispatch(state, command, args):
    if command == "INIT":
        return cmd_init(state, args)
    if command == "OFFER":
        return cmd_offer(state, args)
    if command == "PLACE":
        return cmd_place(state, args, take_snapshot)
    if command == "UNDO":
        return cmd_undo(state, args)
    if command == "STATE":
        return cmd_state(state, args)
    if command == "CELL":
        return cmd_cell(state, args)
    if command == "SCORES":
        return cmd_scores(state, args)
    if command == "STATS":
        return cmd_stats(state, args)
    return ["ERR BAD_CMD"]


def run_stream(stream, state):
    for line in stream:
        command, args = read_command(line)
        if command is None:
            continue
        if command == "QUIT":
            break
        for out in dispatch(state, command, args):
            print(out)
    return 0


def main():
    state = new_state()
    return run_stream(sys.stdin, state)


if __name__ == "__main__":
    sys.exit(main())
