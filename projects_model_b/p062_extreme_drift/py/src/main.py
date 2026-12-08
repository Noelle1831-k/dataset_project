"""Extreme Drift command router and the stdin -> stdout engine loop."""

import sys

from lexer import LexError, check_arity, parse_unsigned, tokenize
from metrics import MetricsCalculator
from ops import OperationEngine
from search import CLASS_FILTERS, filter_drivers, leaderboard


def handle(engine, tokens):
    """Dispatch one tokenized line; return (output_lines, should_stop)."""
    head = check_arity(tokens)
    if head in ("EXIT", "QUIT"):
        return ["BYE"], True
    if head == "INIT":
        return engine.op_init(tokens), False
    if head == "REGISTER":
        return engine.op_register(tokens), False
    if head == "RUN":
        return engine.op_run(tokens), False
    if head == "TUNE":
        return engine.op_tune(tokens), False
    if head == "INSPECT":
        return engine.op_inspect(tokens), False
    if head == "FILTER":
        floor = parse_unsigned(tokens[1], 0, 2000000000)
        if tokens[2] not in CLASS_FILTERS:
            raise LexError("ARG")
        return filter_drivers(engine.registry.all_drivers(), floor, tokens[2]), False
    if head == "LEADERBOARD":
        top_k = parse_unsigned(tokens[1], 1, 64)
        return leaderboard(engine.registry.all_drivers(), top_k), False
    if head == "STATS":
        return [MetricsCalculator(engine.registry.all_drivers()).render()], False
    if head == "ROLLBACK":
        return engine.op_rollback(tokens), False
    return ["ERR SYNTAX"], False


def main():
    """Read protocol lines until EXIT, QUIT or EOF; always exit 0."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = handle(engine, tokenize(line))
        except LexError as err:
            lines, stop = ["ERR %s" % err.code], False
        for out in lines:
            print(out)
        if stop:
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
