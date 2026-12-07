"""Command router and stdin -> stdout protocol loop."""

import sys

from lexer import (COMMANDS, EXIT_WORDS, is_blank, parse_keyvals,
                   split_command, tokenize)
from metrics import score_lines, state_lines, stats_lines
from ops import OperationEngine, failure
from search import run_query


def route(engine, command, args):
    """Dispatch one parsed command to its domain handler."""
    if command not in COMMANDS:
        return failure("UNKNOWN")
    kv = parse_keyvals(args)
    if kv is None:
        return failure("BAD_ARG")
    if command == "INIT":
        return engine.handle_init(kv)
    if command == "MOVE":
        return engine.handle_move(kv)
    if command == "COLLECT":
        return engine.handle_collect(kv)
    if command == "UNDO":
        return engine.handle_undo(kv)
    if command == "QUERY":
        return run_query(engine.registry, kv)
    if args:
        return failure("BAD_ARG")
    if not engine.registry.ready:
        return failure("NO_INIT")
    if command == "STATE":
        return {"ok": True, "lines": state_lines(engine.registry)}
    if command == "SCORE":
        return {"ok": True, "lines": score_lines(engine.registry)}
    return {"ok": True, "lines": stats_lines(engine.registry)}


def main():
    """Read protocol lines until EOF or an explicit exit word."""
    engine = OperationEngine()
    for raw in sys.stdin:
        if is_blank(raw):
            continue
        command, args = split_command(tokenize(raw))
        if command in EXIT_WORDS:
            break
        result = route(engine, command, args)
        for line in result["lines"]:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
