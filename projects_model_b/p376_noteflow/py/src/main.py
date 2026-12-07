"""Command router and stdin-to-stdout loop for NoteFlow."""

import sys

from domain import FlowError
from lexer import tokenize
from metrics import inspect_note
from ops import OperationEngine
from search import filter_notes


def dispatch(engine, raw):
    """Execute one line and return output lines plus an optional stop flag."""
    parts = tokenize(raw)
    if not parts:
        return [], False
    command = parts[0].upper()
    args = parts[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "CREATE":
        return [engine.create(args)], False
    if command == "UPDATE":
        return [engine.update(args)], False
    if command == "REMOVE":
        return [engine.remove(args)], False
    if command == "LINK":
        return [engine.link(args)], False
    if command == "ROLLBACK":
        return [engine.rollback(args)], False
    if command == "FILTER":
        return filter_notes(engine.registry, args), False
    if command == "INSPECT":
        if len(args) != 1:
            raise FlowError("MISSING_ARGS")
        from lexer import parse_id
        return [inspect_note(engine.registry, parse_id(args[0]))], False
    raise FlowError("UNKNOWN_COMMAND")


def main():
    """Consume protocol lines until EXIT, QUIT, or EOF."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            lines, stop = dispatch(engine, raw)
            for line in lines:
                print(line)
            if stop:
                return 0
        except FlowError as error:
            print("ERR " + error.code)
        except ValueError as error:
            print("ERR " + str(error))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
