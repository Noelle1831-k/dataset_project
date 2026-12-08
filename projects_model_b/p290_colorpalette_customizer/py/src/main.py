"""Palette command router and stdin-to-stdout session loop."""

import sys

from domain import DomainError
from lexer import LexError, tokenize
from metrics import render_report
from ops import OperationEngine
from search import apply_filter, apply_leaderboard

TERMINATORS = ("EXIT", "QUIT")


def dispatch(engine, command, tokens):
    """Evaluate one command and return either a line or a stop signal."""
    if command in TERMINATORS:
        if tokens:
            raise LexError("SYNTAX")
        return None
    if command == "REGISTER":
        return engine.register(tokens)
    if command == "ADJUST":
        return engine.adjust(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    colors = engine.registry.values()
    if command == "FILTER":
        return apply_filter(colors, tokens)
    if command == "LEADERBOARD":
        return apply_leaderboard(colors, tokens)
    if command == "REPORT":
        if tokens:
            raise LexError("SYNTAX")
        return render_report(colors)
    raise LexError("UNKNOWN_CMD")


def run(stream):
    """Consume protocol lines until EOF or an explicit terminator."""
    engine = OperationEngine()
    for raw_line in stream:
        line = raw_line.rstrip("\r\n")
        if not line.strip():
            continue
        try:
            command, tokens = tokenize(line)
            result = dispatch(engine, command, tokens)
            if result is None:
                return
            print(result)
        except (LexError, DomainError) as exc:
            code = getattr(exc, "code", None)
            print(f"ERR {code if code is not None else 'RANGE'}")


if __name__ == "__main__":
    run(sys.stdin)
