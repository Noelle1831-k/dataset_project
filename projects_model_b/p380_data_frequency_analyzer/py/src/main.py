"""Command router and stdin -> stdout protocol loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from domain import ERR_BAD_ARG, ERR_RANGE, ERR_SYNTAX, ERR_UNKNOWN
from lexer import (
    ROLLBACK_MAX,
    TOP_K_MAX,
    TOP_K_MIN,
    decode_int,
    is_id,
    is_label,
    tokenize,
)
from ops import OperationEngine
from registry import Registry


def dispatch(engine, tokens):
    """Route one tokenized command; return (reply lines, stop flag)."""
    verb = tokens[0]
    args = tokens[1:]
    if verb in ("EXIT", "QUIT"):
        if args:
            return [ERR_SYNTAX], False
        return [], True
    if verb == "REGISTER":
        if len(args) != 2:
            return [ERR_SYNTAX], False
        ds_id, label = args
        if not is_id(ds_id) or not is_label(label):
            return [ERR_BAD_ARG], False
        return engine.register(ds_id, label), False
    if verb == "ADD":
        if len(args) != 2:
            return [ERR_SYNTAX], False
        if not is_id(args[0]):
            return [ERR_BAD_ARG], False
        value = decode_int(args[1])
        if value is None:
            return [ERR_BAD_ARG], False
        return engine.add(args[0], value), False
    if verb == "FREQ":
        if len(args) != 1:
            return [ERR_SYNTAX], False
        if not is_id(args[0]):
            return [ERR_BAD_ARG], False
        return engine.freq(args[0]), False
    if verb == "LEADERBOARD":
        if len(args) != 2:
            return [ERR_SYNTAX], False
        if not is_id(args[0]):
            return [ERR_BAD_ARG], False
        limit = decode_int(args[1])
        if limit is None:
            return [ERR_BAD_ARG], False
        if limit < TOP_K_MIN or limit > TOP_K_MAX:
            return [ERR_RANGE], False
        return engine.leaderboard(args[0], limit), False
    if verb == "STATS":
        if len(args) != 1:
            return [ERR_SYNTAX], False
        if not is_id(args[0]):
            return [ERR_BAD_ARG], False
        return engine.stats(args[0]), False
    if verb == "FILTER":
        if len(args) != 3:
            return [ERR_SYNTAX], False
        if not is_id(args[0]):
            return [ERR_BAD_ARG], False
        low = decode_int(args[1])
        high = decode_int(args[2])
        if low is None or high is None:
            return [ERR_BAD_ARG], False
        if low > high:
            return [ERR_RANGE], False
        return engine.filter_range(args[0], low, high), False
    if verb == "ROLLBACK":
        if len(args) != 1:
            return [ERR_SYNTAX], False
        steps = decode_int(args[0])
        if steps is None:
            return [ERR_BAD_ARG], False
        if steps < 0 or steps > ROLLBACK_MAX:
            return [ERR_RANGE], False
        return engine.rollback(steps), False
    if verb == "INSPECT":
        if len(args) != 1:
            return [ERR_SYNTAX], False
        if not is_id(args[0]):
            return [ERR_BAD_ARG], False
        return engine.inspect(args[0]), False
    return [ERR_UNKNOWN], False


def run(stream):
    """Consume protocol lines and emit replies; returns process code."""
    engine = OperationEngine(Registry())
    output = []
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        lines, stop = dispatch(engine, tokens)
        for line in lines:
            output.append(line)
        if stop:
            break
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
