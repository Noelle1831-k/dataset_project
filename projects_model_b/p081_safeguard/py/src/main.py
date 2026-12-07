"""Command router and the stdin -> stdout line-protocol loop."""

import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search

TERMINATORS = ("EXIT", "QUIT")


def run_rank(engine, fields):
    """RANK [k=..][type=..][minposture=..][maxrisk=..] handler."""
    err = lexer.check_shape(fields, search.RANK_ALLOWED, ())
    if err is not None:
        return ["ERR " + err]
    bounds, err = search.parse_bounds(fields)
    if err is not None:
        return ["ERR " + err]
    board = search.rank(
        engine.registry.ordered(),
        bounds["type"],
        bounds["minposture"],
        bounds["maxrisk"],
        bounds["k"],
    )
    return search.render(board["rows"], board["total"])


def run_rollback(engine, fields):
    """ROLLBACK steps=<1..100> handler."""
    err = lexer.check_shape(fields, ("steps",), ("steps",))
    if err is not None:
        return ["ERR " + err]
    steps = lexer.decode_int(fields["steps"])
    if steps is None:
        return ["ERR ARG"]
    if steps < domain.STEPS_MIN or steps > domain.STEPS_MAX:
        return ["ERR RANGE"]
    if engine.journal.is_empty():
        return ["ERR EMPTY"]
    if steps > engine.journal.depth():
        return ["ERR RANGE"]
    replayed = journal.replay(engine.journal, engine.registry, steps)
    engine.seq += 1
    return ["ROLLBACK steps=%d seq=%d" % (replayed, engine.seq)]


def run_report(engine, fields):
    """REPORT handler with no accepted fields."""
    err = lexer.check_shape(fields, (), ())
    if err is not None:
        return ["ERR " + err]
    calculator = metrics.MetricsCalculator(engine.registry.ordered())
    return metrics.render_report(calculator)


def dispatch(engine, tokens):
    """Route one parsed command to its handler."""
    handlers = {
        "ENROLL": engine.enroll,
        "UPDATE": engine.update,
        "THREAT": engine.threat,
        "SCAN": engine.scan,
        "RANK": lambda fields: run_rank(engine, fields),
        "ROLLBACK": lambda fields: run_rollback(engine, fields),
        "REPORT": lambda fields: run_report(engine, fields),
    }
    handler = handlers.get(tokens.command)
    if handler is None:
        return ["ERR SYNTAX"]
    return handler(tokens.fields)


def main():
    """Read stdin until EOF or an explicit terminator."""
    engine = ops.OperationEngine(registry.Registry(), journal.Journal())
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = lexer.tokenize(line)
        if tokens is None:
            print("ERR SYNTAX")
            continue
        if tokens.command in TERMINATORS:
            if tokens.fields:
                print("ERR SYNTAX")
                continue
            break
        for line_out in dispatch(engine, tokens):
            print(line_out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
