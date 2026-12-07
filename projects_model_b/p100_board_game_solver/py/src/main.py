"""Command router and stdin-to-stdout loop for the board game solver."""

import sys

from lexer import parse_pairs, tokenize
from metrics import report
from ops import OperationEngine
from search import filter_units, rank_units

EXIT_WORDS = ("EXIT", "QUIT")


def route(engine, command, pairs):
    """Dispatch one parsed command to its owning module."""
    if command == "INIT":
        return engine.initialize(pairs)
    if command == "ADD":
        return engine.add_unit(pairs)
    if command == "MOVE":
        return engine.move_unit(pairs)
    if command == "FILTER":
        return filter_units(engine, pairs)
    if command == "RANK":
        return rank_units(engine, pairs)
    if command == "REPORT":
        return report(engine, pairs)
    if command == "UNDO":
        return engine.undo(pairs)
    return "UNKNOWN", []


def process_line(engine, line):
    """Parse and execute a line, returning rendered output and stop state."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    if command in EXIT_WORDS:
        return [], True
    pairs, err = parse_pairs(tokens[1:])
    if err:
        return ["ERR " + err], False
    err, lines = route(engine, command, pairs)
    if err:
        return ["ERR " + err], False
    return lines, False


def main():
    """Run until EOF or an explicit exit word, always returning success."""
    engine = OperationEngine()
    for raw in sys.stdin:
        lines, stop = process_line(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
