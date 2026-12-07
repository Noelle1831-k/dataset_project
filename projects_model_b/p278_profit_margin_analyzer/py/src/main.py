"""Table-driven command dispatch and stdin-to-stdout protocol loop."""

import sys

from lexer import parse_line
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import run_filter, run_leaderboard
from metrics import MetricsCalculator, run_report


def execute(command, params, engine, registry, calculator):
    """Return response lines and whether the session should stop."""
    if command in ("EXIT", "QUIT"):
        if params:
            return ["ERR ARG"], False
        return [], True
    if command == "REGISTER":
        return engine.register(params), False
    if command == "UPDATE":
        return engine.update(params), False
    if command == "REMOVE":
        return engine.remove(params), False
    if command == "ROLLBACK":
        return engine.rollback(params), False
    if command == "FILTER":
        return run_filter(registry, params), False
    if command == "LEADERBOARD":
        return run_leaderboard(registry, params), False
    if command == "REPORT":
        return run_report(registry, calculator, params), False
    return ["ERR UNKNOWN"], False


def run():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    calculator = MetricsCalculator()
    for raw in sys.stdin:
        command, params, error = parse_line(raw)
        if error:
            print(error)
            continue
        if not command:
            continue
        lines, stop = execute(command, params, engine, registry, calculator)
        for line in lines:
            print(line)
        if stop:
            break


if __name__ == "__main__":
    run()
