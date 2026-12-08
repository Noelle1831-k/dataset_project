"""PaintPal stdin-to-stdout router and deterministic command loop."""

import sys

from journal import JournalLog
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Repository
from search import StrokeSearch
from lexer import tokenize


def build_router(engine, search, metrics):
    """Return the command table used by the REPL loop."""
    mutations = {
        "ADD": engine.add,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "ROLLBACK": engine.rollback,
    }

    def dispatch(tokens):
        command = tokens[0].upper()
        args = tokens[1:]
        if command in ("EXIT", "QUIT"):
            if args:
                return ["ERR BAD_SYNTAX"], True
            return [], True
        if command in mutations:
            return [mutations[command](args)], False
        if command == "FILTER":
            return search.execute(args), False
        if command == "REPORT":
            if args:
                return ["ERR BAD_SYNTAX"], False
            return metrics.report(), False
        return ["ERR UNKNOWN_CMD"], False

    return dispatch


def run(stdin, stdout):
    """Drive one complete protocol session and return process status."""
    registry = Repository()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    search = StrokeSearch(registry)
    metrics = MetricsCalculator(registry, engine)
    dispatch = build_router(engine, search, metrics)
    for raw in stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        lines, stop = dispatch(tokens)
        for line in lines:
            print(line, file=stdout)
        if stop:
            break
    return 0


def main():
    """CLI entry point; always exits cleanly after protocol errors."""

    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
