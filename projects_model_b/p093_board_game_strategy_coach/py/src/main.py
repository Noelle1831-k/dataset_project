"""Command router and stdin -> stdout loop for the strategy coach."""

import sys

from lexer import decode_int, keys_are, parse_keyvals, tokenize
from ops import OperationEngine


def run_line(engine, line):
    """Dispatch one non-empty input line, returning output lines and stop flag."""
    tokens = tokenize(line)
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return [], True
    fields = parse_keyvals(tokens)
    if fields is None:
        return ["ERR BAD_SYNTAX"], False
    if command == "INIT":
        return [engine.init(fields)], False
    if command == "REGISTER":
        return [engine.register(fields)], False
    if command == "UPDATE":
        return [engine.update(fields)], False
    if command == "REMOVE":
        return [engine.remove(fields)], False
    if command == "EVAL":
        return [engine.evaluate(fields)], False
    if command == "ROLLBACK":
        return [engine.rollback(fields)], False
    if command == "LEADERBOARD":
        return engine.leaderboard(fields), False
    return ["ERR UNKNOWN_CMD"], False


def main():
    """Read commands until EOF or an explicit exit."""
    engine = OperationEngine()
    for line in sys.stdin:
        if not line.strip():
            continue
        lines, stop = run_line(engine, line)
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
