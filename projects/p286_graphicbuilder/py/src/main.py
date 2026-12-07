"""Stdin/stdout dispatcher for the GraphicBuilder scene engine."""

import sys

from parser import split_line
from store import init_state
from mutations import add_shape, delete_shape, update_shape
from history import undo_state
from query import list_command
from ranking import top_command
from analytics import stats_command


def execute_line(state, line):
    """Route one protocol line and return printable output rows."""
    parsed = split_line(line)
    if parsed is None:
        return []
    command, args = parsed
    if command == "ADD":
        return [add_shape(state, args)]
    if command == "SET":
        return [update_shape(state, args)]
    if command == "DEL":
        return [delete_shape(state, args)]
    if command == "UNDO":
        if args:
            return ["ERR SYNTAX"]
        return [undo_state(state)]
    if command == "LIST":
        return list_command(state, args)
    if command == "TOP":
        return top_command(state, args)
    if command == "STATS":
        return [stats_command(state, args)]
    return ["ERR UNKNOWN"]


def run(stream):
    """Consume protocol lines until EOF or an explicit QUIT."""
    state = init_state()
    for raw in stream:
        parsed = split_line(raw)
        if parsed is None:
            continue
        if parsed[0] == "QUIT":
            break
        for row in execute_line(state, raw):
            print(row)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
