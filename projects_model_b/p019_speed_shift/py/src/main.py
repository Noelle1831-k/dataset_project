"""Table-driven command router and the stdin -> stdout CLI loop."""

import sys

from lexer import tokenize, decode_bounded
from registry import Registry
from journal import Journal
import ops
import search
import metrics

STOP_WORDS = ("EXIT", "QUIT", "EOF")
BAD_SYNTAX = ["ERR BAD_SYNTAX"]


def handle_filter(reg, tokens):
    """FILTER <min_top> <min_grip>."""
    if len(tokens) != 3:
        return BAD_SYNTAX
    min_top = decode_bounded(tokens[1], 0, 400)
    min_grip = decode_bounded(tokens[2], 0, 100)
    if min_top is None or min_grip is None:
        return ["ERR BAD_ARG"]
    return search.render_filter(reg.all_cars(), min_top, min_grip)


def handle_board(reg, tokens):
    """LEADERBOARD <race_id> [k]."""
    if len(tokens) != 2 and len(tokens) != 3:
        return BAD_SYNTAX
    race = reg.get_race(tokens[1])
    if race is None:
        return ["ERR NOT_FOUND"]
    limit = None
    if len(tokens) == 3:
        limit = decode_bounded(tokens[2], 1, 64)
        if limit is None:
            return ["ERR BAD_ARG"]
    return search.render_board(race, limit)


def dispatch(reg, jrn, tokens):
    """Route one tokenised line to its handler and return output lines."""
    verb = tokens[0].upper()
    if verb == "REGISTER":
        return ops.op_register(reg, tokens)
    if verb == "RACE":
        return ops.op_race(reg, tokens)
    if verb == "SHIFT":
        return ops.op_shift(reg, jrn, tokens)
    if verb == "ROLLBACK":
        return ops.op_rollback(reg, jrn, tokens)
    if verb == "FILTER":
        return handle_filter(reg, tokens)
    if verb == "LEADERBOARD":
        return handle_board(reg, tokens)
    if verb == "STATS":
        if len(tokens) != 2:
            return BAD_SYNTAX
        return metrics.render_stats(reg.get_race(tokens[1]))
    return BAD_SYNTAX


def run(stream):
    """Consume lines until EXIT/QUIT/EOF, printing each handler reply."""
    reg = Registry()
    jrn = Journal()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() in STOP_WORDS:
            break
        try:
            lines = dispatch(reg, jrn, tokens)
        except Exception:
            lines = BAD_SYNTAX
        for line in lines:
            print(line)
    sys.stdout.flush()
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
