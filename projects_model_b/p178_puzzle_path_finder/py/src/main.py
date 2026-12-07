"""Command router and stdin -> stdout line-protocol loop."""

import sys

from journal import JournalLog
from lexer import is_comment, split_pairs, tokenize
from metrics import eval_line, state_line, stats_line
from ops import (op_init, op_place, op_remove, op_rotate, op_step,
                 op_undo, op_wall)
from registry import Registry
from search import op_query, op_rank

MUTATORS = {"WALL": op_wall, "PLACE": op_place, "REMOVE": op_remove,
            "ROTATE": op_rotate, "STEP": op_step}
READERS = {"QUERY": op_query, "RANK": op_rank}
STOP_WORDS = ("EXIT", "QUIT", "EOF")


def dispatch(reg, journal, command, pairs):
    """Route one decoded command to its operation, reader or scalar reply."""
    if command == "INIT":
        journal.push(reg.snapshot())
        code, line = op_init(reg, pairs)
        if code is not None:
            journal.pop()
            return (code, [])
        journal.clear()
        return (None, [line])
    if command in MUTATORS:
        journal.push(reg.snapshot())
        code, line = MUTATORS[command](reg, pairs)
        if code is not None:
            journal.pop()
            return (code, [])
        return (None, [line])
    if command == "UNDO":
        code, line = op_undo(reg, journal, pairs)
        return (code, [] if code is not None else [line])
    if command == "STATE":
        return (None, [state_line(reg)])
    if command == "EVAL":
        return (("NO_LEVEL", []) if not reg.active else (None, [eval_line(reg)]))
    if command == "STATS":
        return (("NO_LEVEL", []) if not reg.active else (None, [stats_line(reg)]))
    if command in READERS:
        return READERS[command](reg, pairs)
    return ("UNKNOWN_CMD", [])


def emit(code, lines, stdout):
    """Print either the ERR token or the queued reply lines."""
    if code is not None:
        stdout.write("ERR " + code + "\n")
        return
    for line in lines:
        stdout.write(line + "\n")


def run(stdin, stdout):
    """Consume protocol lines until EOF or an EXIT/QUIT word."""
    reg = Registry()
    journal = JournalLog()
    for raw in stdin:
        tokens = tokenize(raw)
        if not tokens or is_comment(tokens):
            continue
        command, pairs = split_pairs(tokens)
        if pairs is None:
            emit("BAD_ARG", [], stdout)
            continue
        if command in STOP_WORDS:
            break
        code, lines = dispatch(reg, journal, command, pairs)
        emit(code, lines, stdout)
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
