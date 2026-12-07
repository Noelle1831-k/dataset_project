"""Command router and stdin to stdout engine loop."""

import sys

from domain import DomainError
from journal import JournalLog
from lexer import LexError, decode_frame, parse_pairs
from metrics import report_lines
from ops import ADD_KEYS, UPDATE_KEYS, OperationEngine
from registry import Registry
from search import filter_tasks, plan_lines

FILTER_KEYS = {"key", "op", "val"}
ROLLBACK_KEYS = {"n"}
STOP_COMMANDS = ("EXIT", "QUIT")


def dispatch(engine, command, tokens):
    """Map one decoded command onto its engine operation."""
    if command == "ADD":
        return engine.add(parse_pairs(tokens, ADD_KEYS))
    if command == "UPDATE":
        return engine.update(parse_pairs(tokens, UPDATE_KEYS))
    if command == "REMOVE":
        return engine.remove(parse_pairs(tokens, {"id"}))
    if command == "INSPECT":
        return engine.inspect(parse_pairs(tokens, {"id"}))
    if command == "ROLLBACK":
        return engine.rollback(parse_pairs(tokens, ROLLBACK_KEYS))
    if command == "FILTER":
        return filter_tasks(engine.registry, parse_pairs(tokens, FILTER_KEYS))
    if command == "PLAN" or command == "REPORT":
        if tokens:
            raise DomainError("SYNTAX")
        if command == "PLAN":
            return plan_lines(engine.registry)
        return report_lines(engine.registry)
    raise DomainError("UNKNOWN_CMD")


def run(stream, out):
    """Consume the line protocol until EOF or an explicit stop command."""
    engine = OperationEngine(Registry(), JournalLog())
    for line in stream:
        command, tokens = decode_frame(line)
        if command is None:
            continue
        if command in STOP_COMMANDS:
            return 0
        try:
            lines = dispatch(engine, command, tokens)
        except (DomainError, LexError) as err:
            out.write("ERR %s\n" % getattr(err, "code", "BAD_ARG"))
            continue
        for text in lines:
            out.write(text + "\n")
    return 0


def main():
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
