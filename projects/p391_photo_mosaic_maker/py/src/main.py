"""Stdin-to-stdout command router for the Photo Mosaic Maker engine."""

import sys

from store import Engine
from parser import tokenize
from mutations import command_canvas, command_erase, command_place, command_tile
from history import command_undo
from ranking import command_rank
from analytics import command_stats


def dispatch(state, line):
    """Execute one protocol line and return its output records."""
    tokens = tokenize(line)
    if not tokens:
        return []
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "CANVAS":
        return command_canvas(state, args)
    if command == "TILE":
        return command_tile(state, args)
    if command == "PLACE":
        return command_place(state, args)
    if command == "ERASE":
        return command_erase(state, args)
    if command == "UNDO":
        return command_undo(state, args)
    if command == "RANK":
        return command_rank(state, args)
    if command == "STATS":
        return command_stats(state, args)
    return ["ERR UNKNOWN_CMD"]


def run(instream):
    """Consume protocol lines until QUIT or EOF, always continuing after errors."""
    state = Engine()
    for raw in instream:
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if line.upper() == "QUIT":
            break
        try:
            output = dispatch(state, line)
        except (ValueError, IndexError):
            output = ["ERR INTERNAL"]
        for record in output:
            print(record)


def main():
    """CLI entry point."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
