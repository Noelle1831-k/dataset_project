"""Stdin-to-stdout command router for the dice tower engine."""

import sys

from lexer import ParseError, parse_line
from ops import OperationEngine


def dispatch(engine, command, fields):
    """Route one decoded command to its operation or raise ParseError."""
    if command == "INIT":
        return engine.op_init(fields)
    if command == "ROLL":
        return engine.op_roll(fields)
    if command == "INSPECT":
        return engine.op_inspect(fields)
    if command == "FILTER":
        return engine.op_filter(fields)
    if command == "LEADERBOARD":
        return engine.op_leaderboard(fields)
    if command == "UNDO":
        return engine.op_undo(fields)
    if command == "STATS":
        return engine.op_stats(fields)
    raise ParseError("UNKNOWN")


def handle_line(engine, line):
    """Handle a line and return (text, should_stop)."""
    try:
        command, fields = parse_line(line)
    except ParseError as error:
        return "ERR %s" % error.code, False
    if command is None:
        return "", False
    if command in ("EXIT", "QUIT"):
        if fields:
            return "ERR ARG", False
        return "BYE", True
    try:
        return dispatch(engine, command, fields), False
    except ParseError as error:
        return "ERR %s" % error.code, False


def run():
    """Read lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        text, stop = handle_line(engine, raw)
        if text:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
