"""Command router and stdin-to-stdout engine loop."""

import sys

from journal import JournalLog
from lexer import LexError, parse_fields, split_command
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Repository
from search import SearchService


def dispatch(command, fields, engine, search, metrics, repo):
    """Route one parsed command to its domain service."""
    if command == "INIT":
        return engine.initialize(fields)
    if command == "DEPLOY":
        return engine.deploy(fields)
    if command == "MOVE":
        return engine.move(fields)
    if command == "ENGAGE":
        return engine.engage(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "FILTER":
        return search.filter(repo, fields)
    if command == "REPORT":
        return metrics.report(repo, fields)
    raise LexError("UNKNOWN_COMMAND")


def emit(lines):
    """Print each handler line exactly once."""
    for line in lines:
        print(line)


def run():
    """Consume protocol lines until EOF or a clean exit command."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    search = SearchService()
    metrics = MetricsCalculator()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command, tokens = split_command(raw)
            if command in ("EXIT", "QUIT"):
                return 0
            fields = parse_fields(tokens)
            lines = dispatch(command, fields, engine, search, metrics, repo)
            emit(lines)
        except LexError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(run())
