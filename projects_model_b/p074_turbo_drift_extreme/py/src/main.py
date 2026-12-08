"""Turbo Drift Extreme table router and stdin-to-stdout command loop."""

import sys

from journal import JournalLog
from lexer import LexError, parse_fields, tokenize
from metrics import compute_stats, format_stats
from ops import OperationEngine
from registry import Repository
from search import execute_filter, execute_leaderboard


def dispatch(engine, repository, fields, command):
    """Route one parsed command and return (response lines, stop flag)."""
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return engine.register(fields)
    if command == "TUNE":
        return engine.tune(fields)
    if command == "RUN":
        return engine.run(fields)
    if command == "UNDO":
        return engine.undo() if not fields else (["ERR ARG"], False)
    if command == "FILTER":
        return execute_filter(repository, fields)
    if command == "LEADERBOARD":
        return execute_leaderboard(repository, fields)
    if command == "STATS":
        if fields:
            return ["ERR ARG"], False
        return [format_stats(compute_stats(repository.all_drivers()))], False
    return ["ERR CMD"], False


def process_line(engine, repository, line):
    """Tokenize and execute one physical input line."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    fields = parse_fields(tokens[1:])
    return dispatch(engine, repository, fields, command)


def main():
    """Run the engine until EOF or an explicit EXIT/QUIT command."""
    repository = Repository()
    engine = OperationEngine(repository, JournalLog())
    for line in sys.stdin:
        try:
            lines, stop = process_line(engine, repository, line)
        except LexError:
            lines, stop = ["ERR ARG"], False
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
