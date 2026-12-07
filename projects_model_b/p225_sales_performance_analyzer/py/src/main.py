"""Entry point: command table router and stdin -> stdout loop."""

import sys

import metrics
import search
from journal import JournalLog
from lexer import LexError, parse_fields, require_keys, split_command, tokenize
from ops import OperationEngine
from registry import Registry


def build_engine():
    """Compose the registry, journal and operation engine."""
    registry = Registry()
    journal = JournalLog()
    return OperationEngine(registry, journal)


def cmd_register(engine, fields):
    return engine.register(fields)


def cmd_close(engine, fields):
    return engine.close(fields)


def cmd_refund(engine, fields):
    return engine.refund(fields)


def cmd_inspect(engine, fields):
    return engine.inspect(fields)


def cmd_filter(engine, fields):
    return metrics.format_selection(search.select(engine.registry, fields))


def cmd_leaderboard(engine, fields):
    return metrics.format_leaderboard(search.leaderboard(engine.registry, fields))


def cmd_report(engine, fields):
    require_keys(fields, ())
    return metrics.compute_report(engine.registry)


def cmd_rollback(engine, fields):
    return engine.rollback(fields)


ROUTES = {
    "REGISTER": cmd_register,
    "CLOSE": cmd_close,
    "REFUND": cmd_refund,
    "INSPECT": cmd_inspect,
    "FILTER": cmd_filter,
    "LEADERBOARD": cmd_leaderboard,
    "REPORT": cmd_report,
    "ROLLBACK": cmd_rollback,
}


def dispatch(engine, line):
    """Translate one input line into reply lines; returns None to stop."""
    tokens = tokenize(line)
    if not tokens:
        return []
    verb, args = split_command(tokens)
    if verb in ("EXIT", "QUIT"):
        return None
    handler = ROUTES.get(verb)
    if handler is None:
        raise LexError("ERR SYNTAX", verb)
    return handler(engine, parse_fields(args))


def run():
    """Read commands until EOF, printing every reply line immediately."""
    engine = build_engine()
    for raw in sys.stdin:
        line = raw.rstrip("\n")
        try:
            lines = dispatch(engine, line)
        except LexError as error:
            print(error.code, flush=True)
            continue
        if lines is None:
            return 0
        for out in lines:
            print(out, flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(run())
