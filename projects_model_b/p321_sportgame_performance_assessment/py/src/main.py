"""Command router and stdin-to-stdout loop for the assessment engine."""
import sys

from journal import Journal
from lexer import command_of, split_tokens
from metrics import run_report
from ops import OperationEngine
from registry import Registry
from search import run_filter, run_leaderboard


def route(engine, command, tokens):
    if command == "FILTER":
        return run_filter(engine.registry, tokens[1:])
    if command == "LEADERBOARD":
        return run_leaderboard(engine.registry, tokens[1:])
    if command == "REPORT":
        return run_report(engine.registry, tokens[1:])
    return engine.handle(command, tokens)


def execute_line(engine, line):
    tokens = split_tokens(line)
    command = command_of(tokens)
    if command is None:
        return True, False, []
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            return False, False, ["ERR SYNTAX"]
        return True, True, []
    ok, lines = route(engine, command, tokens)
    return ok, False, lines


def run():
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        ok, stop, lines = execute_line(engine, line)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
