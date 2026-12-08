"""Command router and stdin-to-stdout loop for the quest engine."""
import sys

from lexer import LexError, parse_fields, tokenize
from metrics import render_report
from ops import OperationEngine
from search import render_filter


def dispatch(engine, line):
    """Handle one protocol line and return output lines plus a stop flag."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0]
    fields = parse_fields(tokens[1:])
    if command in ("EXIT", "QUIT"):
        if fields:
            raise LexError("SYNTAX")
        return ["OK BYE"], True
    if command == "REGISTER":
        return engine.register(fields), False
    if command == "UPDATE":
        return engine.update(fields), False
    if command == "REMOVE":
        return engine.remove(fields), False
    if command == "ROLLBACK":
        return engine.rollback(fields), False
    if command == "FILTER":
        return render_filter(engine.repository, fields), False
    if command == "REPORT":
        return render_report(engine.repository, fields), False
    raise LexError("UNKNOWN_CMD")


def run():
    """Consume stdin until EXIT, QUIT, or EOF and print protocol responses."""
    engine = OperationEngine()
    for raw_line in sys.stdin:
        try:
            lines, stop = dispatch(engine, raw_line)
        except LexError as exc:
            print(f"ERR {exc.code}")
            continue
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
