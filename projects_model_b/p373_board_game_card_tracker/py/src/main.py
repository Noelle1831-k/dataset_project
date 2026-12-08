"""Command router and deterministic stdin-to-stdout loop."""
from __future__ import annotations

import sys

from journal import JournalLog
from lexer import LexError, parse_search, split_line
from metrics import report_lines
from ops import OperationEngine
from registry import Repository
from search import search_cards

COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "SEARCH", "REPORT", "ROLLBACK", "QUIT", "EXIT"}


def route(engine: OperationEngine, tokens: list[str]) -> tuple[list[str], bool]:
    """Dispatch one tokenized command, returning response lines and stop flag."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command in {"QUIT", "EXIT"}:
        return [], True
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "SEARCH":
        return search_cards(engine.repository, parse_search(args)), False
    if command == "REPORT":
        if args:
            raise LexError("SYNTAX")
        return report_lines(engine.repository, engine.tick), False
    raise LexError("UNKNOWN")


def run(stdin, stdout) -> int:
    """Process protocol lines until EOF or an explicit exit command."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        try:
            lines, stop = route(engine, tokens)
            for line in lines:
                stdout.write(line + "\n")
            if stop:
                return 0
        except LexError as error:
            stdout.write(f"ERR {error.code}\n")
        except (KeyError, ValueError, OverflowError):
            stdout.write("ERR STATE\n")
    return 0


def main() -> int:
    """CLI entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
