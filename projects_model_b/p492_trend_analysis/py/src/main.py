"""Command router and stdin-to-stdout protocol loop."""

import sys

from journal import JournalLog
from lexer import tokenize
from metrics import run_report
from ops import OperationEngine
from registry import Registry
from search import leaderboard, run_filter


def dispatch(line, engine, registry):
    """Route one non-empty line, returning (output lines, stop flag)."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "TRACK":
        return engine.track(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return run_filter(registry.values(), args), False
    if command == "LEADERBOARD":
        return leaderboard(registry.values(), args), False
    if command == "REPORT":
        return (["ERR ARG"] if args else run_report(registry.values())), False
    return ["ERR SYNTAX"], False


def main():
    """Consume protocol lines until EOF or an explicit exit verb."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        lines, stop = dispatch(line, engine, registry)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
