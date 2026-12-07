"""Command router and stdin -> stdout protocol loop."""

import sys

from domain import SEV_MAX, SEV_MIN
from journal import JournalLog
from lexer import ParseError, parse_line
from metrics import compute_rollup, parse_report, render_report
from ops import OperationEngine
from registry import Registry
from search import (
    filter_entries, leaderboard, parse_filter, parse_leaderboard,
    render_filter, render_leaderboard,
)

EXIT_TOKENS = ("EXIT", "QUIT")


def handle_report(registry, fields):
    """Resolve a report scope, scan it and format the rollup."""
    key, value = parse_report(fields)
    entries = [entry for entry in registry.all_entries() if (
        (entry.patient == value if key == "patient" else entry.symptom == value)
    )]
    stats = compute_rollup(entries)
    if stats is None:
        return ["ERR EMPTY"]
    return [render_report(key, value, stats)]


def handle_filter(registry, fields):
    """Decode criteria, scan the registry and render ordered rows."""
    criteria = parse_filter(fields)
    return render_filter(filter_entries(registry, criteria))


def handle_leaderboard(registry, fields):
    """Decode ranking options and render the top-K aggregate."""
    symptom, rank = parse_leaderboard(fields)
    return render_leaderboard(leaderboard(registry, symptom, rank))


def build_handlers(engine, registry):
    """Wire command tokens to bound handlers."""
    return {
        "LOG": engine.handle_log,
        "UPDATE": engine.handle_update,
        "REMOVE": engine.handle_remove,
        "ROLLBACK": engine.handle_rollback,
        "FILTER": lambda fields: handle_filter(registry, fields),
        "REPORT": lambda fields: handle_report(registry, fields),
        "LEADERBOARD": lambda fields: handle_leaderboard(registry, fields),
    }


def run_stream(stream, out):
    """Consume lines until EOF or an exit token, always returning 0."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    handlers = build_handlers(engine, registry)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, fields = parse_line(line)
        except ParseError as error:
            out.append("ERR " + error.code)
            continue
        if command in EXIT_TOKENS:
            if fields:
                out.append("ERR SYNTAX")
                continue
            out.append("BYE")
            return 0
        handler = handlers.get(command)
        if handler is None:
            out.append("ERR SYNTAX")
            continue
        try:
            out.extend(handler(fields))
        except ParseError as error:
            out.append("ERR " + error.code)
    return 0


def main():
    """Entry point: buffered stdin scan, flushed stdout."""
    lines = []
    run_stream(sys.stdin, lines)
    sys.stdout.write("\n".join(lines))
    if lines:
        sys.stdout.write("\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
