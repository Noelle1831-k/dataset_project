"""Science Analyzer stdin/stdout command router."""
import sys

from journal import JournalLog
from lexer import LexError, tokenize
from metrics import render_filter, render_leaderboard, render_report
from ops import OperationEngine
from registry import Registry
from search import filter_request, leaderboard_request, select_group


def dispatch(command, pairs, registry, engine):
    """Execute one parsed command and return (rendered, stop)."""
    if command in ("EXIT", "QUIT"):
        return "", True
    if command == "REGISTER":
        return engine.register(pairs), False
    if command == "UPDATE":
        return engine.update(pairs), False
    if command == "REMOVE":
        return engine.remove(pairs), False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    if command == "FILTER":
        return render_filter(filter_request(registry, pairs)), False
    if command == "REPORT":
        group, items = select_group(registry, pairs)
        if not items:
            raise LexError("EMPTY")
        return render_report(items, group), False
    if command == "LEADERBOARD":
        _, items = leaderboard_request(registry, pairs)
        if not items:
            raise LexError("EMPTY")
        return render_leaderboard(items), False
    raise LexError("SYNTAX")


def main():
    """Consume protocol lines until explicit exit or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        try:
            parsed = tokenize(line)
            if parsed is None:
                continue
            command, pairs = parsed
            rendered, stop = dispatch(command, pairs, registry, engine)
            if rendered:
                print(rendered)
            if stop:
                break
        except LexError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
