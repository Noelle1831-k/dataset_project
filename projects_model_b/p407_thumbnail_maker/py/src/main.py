"""Thumbnail Maker stdin/stdout command loop."""

import sys

from journal import JournalLog
from lexer import parse_int, split_line, valid_identifier
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import filter_projects, leaderboard

MUTATING = {"CREATE", "UPDATE", "REMOVE", "RENDER"}


def emit(result):
    """Print either a successful line batch or one canonical error."""
    okay, code, lines = result
    if okay:
        for line in lines:
            print(line)
    else:
        print(f"ERR {code}")


def route(tokens, engine, journal, metrics):
    """Dispatch a tokenized command to the proper module."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command in MUTATING:
        if command == "CREATE":
            result = engine.create(args)
        elif command == "UPDATE":
            result = engine.update(args)
        elif command == "REMOVE":
            result = engine.remove(args)
        else:
            result = engine.render(args)
        if result[0]:
            journal.record(command, engine.registry.snapshot())
        emit(result)
        return
    if command == "FILTER":
        emit(filter_projects(engine.registry, args))
    elif command == "LEADERBOARD":
        emit(leaderboard(engine.registry, args))
    elif command == "REPORT":
        if len(args) == 0:
            line = metrics.summary_line()
            print(line if line is not None else "ERR EMPTY")
        elif len(args) == 1 and valid_identifier(args[0]):
            line = metrics.project_line(args[0])
            print(line if line is not None else "ERR NOT_FOUND")
        else:
            print("ERR ARG")
    elif command == "ROLLBACK":
        if len(args) != 1:
            print("ERR SYNTAX")
            return
        steps = parse_int(args[0])
        if steps is None:
            print("ERR ARG")
            return
        okay, code, remaining = journal.rollback(engine.registry, steps)
        if okay:
            print(f"OK ROLLBACK steps={steps} remaining={remaining}")
        else:
            print(f"ERR {code}")
    else:
        print("ERR SYNTAX")


def main():
    """Run until EOF or an explicit exit command."""
    registry = Registry()
    engine = OperationEngine(registry)
    journal = JournalLog(registry.snapshot())
    metrics = MetricsCalculator(registry)
    for raw in sys.stdin:
        okay, tokens = split_line(raw)
        if not okay:
            print("ERR SYNTAX")
            continue
        if not tokens:
            continue
        if tokens[0].upper() in ("EXIT", "QUIT"):
            break
        if len(tokens) > 0:
            route(tokens, engine, journal, metrics)


if __name__ == "__main__":
    main()
