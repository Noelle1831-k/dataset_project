"""Hotel Manager stdin/stdout router and process loop."""

import sys

from lexer import LexError, parse_line, require_no_fields
from metrics import MetricsCalculator
from ops import OperationEngine

MUTATING = {"INIT", "BOOK", "MODIFY", "CANCEL", "STEP", "ROLLBACK"}


def dispatch(engine, command, fields):
    """Route one parsed command and always return one protocol line."""
    if command == "REPORT":
        try:
            require_no_fields(fields)
        except LexError:
            return "ERR BAD_ARG"
        return MetricsCalculator.report(engine.state)
    if command == "INIT":
        return engine.initialize(fields)
    if command == "BOOK":
        return engine.book(fields)
    if command == "MODIFY":
        return engine.modify(fields)
    if command == "CANCEL":
        return engine.cancel(fields)
    if command == "STEP":
        return engine.step(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    return "ERR BAD_ARG"


def main():
    """Read native text lines until EOF or an explicit quit token."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            command, fields = parse_line(raw)
        except LexError:
            print("ERR BAD_ARG")
            continue
        if command is None:
            continue
        if command in ("EXIT", "QUIT"):
            break
        if command not in MUTATING and command != "REPORT":
            print("ERR BAD_ARG")
            continue
        print(dispatch(engine, command, fields))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
