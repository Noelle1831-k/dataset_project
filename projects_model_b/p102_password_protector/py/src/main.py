"""Command router and stdin-to-stdout line protocol loop."""

import sys

from domain import DomainError
from journal import JournalLog
from lexer import ParseError, tokenize
from metrics import render_report
from ops import OperationEngine
from registry import Registry
from search import handle_filter, handle_leaderboard


def dispatch(command, tokens, engine, registry):
    """Execute one parsed command and return output lines."""
    if command == "REGISTER":
        return engine.handle_register(tokens)
    if command == "UPDATE":
        return engine.handle_update(tokens)
    if command == "REMOVE":
        return engine.handle_remove(tokens)
    if command == "ROLLBACK":
        return engine.handle_rollback(tokens)
    if command == "FILTER":
        return handle_filter(registry, tokens)
    if command == "LEADERBOARD":
        return handle_leaderboard(registry, tokens)
    if command == "REPORT":
        if tokens:
            raise ParseError("ARG")
        return render_report(registry)
    raise ParseError("UNKNOWN")


def run_stream(stream):
    """Process every input line independently and recover after errors."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        if not raw.strip():
            continue
        command = raw.strip().split()[0].upper()
        if command in ("EXIT", "QUIT"):
            break
        try:
            command, tokens = tokenize(raw)
            lines = dispatch(command, tokens, engine, registry)
            for line in lines:
                print(line)
        except (ParseError, DomainError) as error:
            print("ERR %s" % error.code)
        except Exception:
            print("ERR INTERNAL")


def main():
    """CLI entry point."""
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
