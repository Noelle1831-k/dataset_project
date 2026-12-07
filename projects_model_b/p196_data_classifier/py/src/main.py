#!/usr/bin/env python3
"""stdin-to-stdout command router for the classifier."""

import sys

import lexer
import metrics
from domain import make_sample
from ops import OperationEngine


def coords(tokens):
    """Decode the x/y suffix or return an error code."""
    x, xerr = lexer.decode_coord(tokens[3])
    if xerr is not None:
        return None, xerr
    y, yerr = lexer.decode_coord(tokens[4])
    if yerr is not None:
        return None, yerr
    return (x, y), None


def parse_sample(tokens):
    """Validate id/class/coordinates for REGISTER and UPDATE."""
    if not lexer.is_identifier(tokens[1]):
        return None, "SYNTAX"
    if not lexer.is_label(tokens[2]):
        return None, "SYNTAX"
    point, error = coords(tokens)
    if error is not None:
        return None, error
    return make_sample(tokens[1], tokens[2], point[0], point[1]), None


def dispatch(engine, tokens):
    """Execute one tokenized command and return (lines, should_stop)."""
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            return ["ERR ARGS"], True
        return [], True
    if command in ("REGISTER", "UPDATE", "REMOVE"):
        if len(tokens) != (2 if command == "REMOVE" else 5):
            return ["ERR ARGS"], False
    if command == "REGISTER":
        sample, error = parse_sample(tokens)
        if error is not None:
            return metrics.format_error(error), False
        return metrics.format_result(engine.register(sample)), False
    if command == "UPDATE":
        sample, error = parse_sample(tokens)
        if error is not None:
            return metrics.format_error(error), False
        return metrics.format_result(engine.update(sample)), False
    if command == "REMOVE":
        if not lexer.is_identifier(tokens[1]):
            return ["ERR SYNTAX"], False
        return metrics.format_result(engine.remove(tokens[1])), False
    if command == "TRAIN":
        if len(tokens) != 1:
            return ["ERR ARGS"], False
        return metrics.format_result(engine.train()), False
    if command == "PREDICT":
        if len(tokens) != 3:
            return ["ERR ARGS"], False
        x, xerr = lexer.decode_coord(tokens[1])
        y, yerr = lexer.decode_coord(tokens[2])
        error = xerr or yerr
        if error is not None:
            return metrics.format_error(error), False
        return metrics.format_result(engine.predict(x, y)), False
    if command == "LEADERBOARD":
        if len(tokens) not in (1, 2, 3):
            return ["ERR ARGS"], False
        limit = 5
        minimum = 0
        if len(tokens) >= 2:
            limit, error = lexer.decode_int(tokens[1], 1, 10)
            if error is not None:
                return metrics.format_error(error), False
        if len(tokens) == 3:
            minimum, error = lexer.decode_int(tokens[2], 0, 10000)
            if error is not None:
                return metrics.format_error(error), False
        return metrics.format_result(engine.leaderboard(limit, minimum)), False
    if command == "ROLLBACK":
        if len(tokens) > 2:
            return ["ERR ARGS"], False
        steps = 1
        if len(tokens) == 2:
            steps, error = lexer.decode_int(tokens[1], 1, 20)
            if error is not None:
                return metrics.format_error(error), False
        return metrics.format_result(engine.rollback(steps)), False
    return ["ERR UNKNOWN"], False


def main():
    """Run the deterministic line loop until EOF or an exit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        stripped = raw.strip()
        if not stripped:
            continue
        try:
            lines, stop = dispatch(engine, lexer.tokenize(stripped))
        except Exception:
            lines, stop = ["ERR INTERNAL"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
