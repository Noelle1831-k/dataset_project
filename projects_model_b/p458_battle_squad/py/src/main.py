#!/usr/bin/env python3
"""Battle Squad stdin-to-stdout command router."""
import sys

from lexer import LexError, require_keys, split_fields, tokenize
from metrics import render_stats
from ops import OperationEngine
from search import run_roster


def dispatch(engine, command, fields):
    """Route one validated command to its owning module."""
    if command == "RECRUIT":
        return engine.recruit(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "DRILL":
        return engine.drill(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "ROSTER":
        return run_roster(engine.registry.units, fields)
    if command == "STATS":
        require_keys(fields, ())
        return render_stats(engine.registry.units, engine.battle)
    raise LexError("UNKNOWN")


def run():
    """Consume lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for line in sys.stdin:
        tokens = tokenize(line)
        if tokens is None:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            break
        try:
            fields = split_fields(tokens[1:])
            for output in dispatch(engine, command, fields):
                print(output)
        except LexError as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    sys.exit(run())
