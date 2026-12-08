"""Stdin to stdout command router for the code duplication finder."""

import sys

from journal import JournalLog
from lexer import Fault, tokenize
from ops import OperationEngine
from registry import Repository

STOP_WORDS = {"EXIT", "QUIT"}


def dispatch(engine, verb, args):
    """Route one verb; return reply lines, or None to stop the loop."""
    if verb in STOP_WORDS:
        return None
    if verb == "REGISTER":
        return engine.handle_register(args)
    if verb == "UPDATE":
        return engine.handle_update(args)
    if verb == "REMOVE":
        return engine.handle_remove(args)
    if verb == "SCAN":
        return engine.handle_scan(args)
    if verb == "FILTER":
        return engine.handle_filter(args)
    if verb == "REPORT":
        return engine.handle_report(args)
    if verb == "ROLLBACK":
        return engine.handle_rollback(args)
    if verb == "METRICS":
        return engine.handle_metrics(args)
    return ["ERR SYNTAX"]


def route(engine, raw):
    """Tokenize a raw line and guard every decoder fault."""
    words = tokenize(raw)
    if not words:
        return []
    try:
        return dispatch(engine, words[0], words[1:])
    except Fault as fault:
        return [fault.code]


def main():
    engine = OperationEngine(Repository(), JournalLog())
    for raw in sys.stdin:
        result = route(engine, raw.rstrip("\n"))
        if result is None:
            break
        for line in result:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
