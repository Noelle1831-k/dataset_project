"""Branch router and stdin -> stdout CLI loop for the headline engine."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import lexer
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import SearchEngine
from metrics import MetricsCalculator


def render_error(code):
    """Canonical error line."""
    return "ERR " + code


def dispatch(verb, fields, engine, searcher, metrics):
    """Route one parsed command to its handler; returns (lines, stop)."""
    if verb in ("EXIT", "QUIT"):
        return [], True
    if verb == "REGISTER":
        return engine.register(fields), False
    if verb == "UPDATE":
        return engine.update(fields), False
    if verb == "REMOVE":
        return engine.remove(fields), False
    if verb == "ROLLBACK":
        return engine.rollback(fields), False
    if verb == "FILTER":
        return searcher.filter(fields), False
    if verb == "LEADERBOARD":
        return searcher.leaderboard(fields), False
    if verb == "REPORT":
        return metrics.report(fields), False
    if verb == "INSPECT":
        return metrics.inspect(fields), False
    return [render_error("UNKNOWN_CMD")], False


def run_stream(stream):
    """Consume the line protocol until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    searcher = SearchEngine(registry)
    metrics = MetricsCalculator(registry)
    for raw in stream:
        line = raw.strip()
        if line == "":
            continue
        verb, raw_fields = lexer.tokenize(line)
        if verb is None:
            continue
        fields, ferr = lexer.collect(raw_fields)
        if ferr is not None:
            print(render_error(ferr))
            continue
        lines, stop = dispatch(verb, fields, engine, searcher, metrics)
        for out in lines:
            print(out)
        if stop:
            break
    return 0


def main():
    """Entry point: read stdin, write stdout, always exit 0."""
    try:
        return run_stream(sys.stdin)
    except BrokenPipeError:
        return 0


if __name__ == "__main__":
    sys.exit(main())
