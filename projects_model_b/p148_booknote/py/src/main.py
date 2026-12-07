#!/usr/bin/env python3
"""BookNote stdin-to-stdout command loop."""
import sys

import metrics
import search
from domain import Book, Note
from journal import Journal
from lexer import CommandError, tokenize
from ops import OperationEngine
from registry import Registry


def dispatch(parsed, engine):
    if parsed.command == "REGISTER":
        return engine.register(parsed.args), False
    if parsed.command == "NOTE":
        return engine.add_note(parsed.args), False
    if parsed.command == "UPDATE":
        return engine.update(parsed.args), False
    if parsed.command == "REMOVE":
        return engine.remove(parsed.args), False
    if parsed.command == "SEARCH":
        return search.search_notes(engine.registry, parsed.args), False
    if parsed.command == "REPORT":
        return metrics.report(engine.registry, parsed.args), False
    if parsed.command == "ROLLBACK":
        return engine.rollback(parsed.args), False
    if parsed.command in ("EXIT", "QUIT"):
        return [], True
    raise CommandError("UNKNOWN_COMMAND")


def run():
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        try:
            parsed = tokenize(raw)
            if parsed is None:
                continue
            lines, stop = dispatch(parsed, engine)
            for line in lines:
                print(line)
            if stop:
                break
        except CommandError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
