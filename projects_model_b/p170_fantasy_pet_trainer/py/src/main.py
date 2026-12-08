"""Command router and deterministic stdin-to-stdout simulation loop."""

import sys

from journal import JournalLog
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import apply_filter, leaderboard
from lexer import tokenize

MUTATIONS = ("REGISTER", "TRAIN", "REMOVE", "ROLLBACK")


def execute(registry, journal, command, args):
    """Dispatch one parsed command and return its output line or None."""
    engine = OperationEngine(registry, journal)
    if command == "REGISTER":
        return engine.register(args)
    if command == "TRAIN":
        return engine.train(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "FILTER":
        return apply_filter(registry, args)
    if command == "LEADERBOARD":
        return leaderboard(registry, args)
    if command == "REPORT":
        if args:
            return "ERR SYNTAX"
        return MetricsCalculator(registry).report()
    if command == "EXIT" or command == "QUIT":
        return None
    return "ERR COMMAND"


def run():
    """Read lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    for raw_line in sys.stdin:
        if raw_line.strip() == "":
            continue
        parsed = tokenize(raw_line)
        if parsed is None:
            print("ERR SYNTAX")
            continue
        command, args = parsed
        if command in ("EXIT", "QUIT"):
            if args:
                print("ERR SYNTAX")
                continue
            break
        line = execute(registry, journal, command, args)
        if line is not None:
            print(line)


if __name__ == "__main__":
    run()
