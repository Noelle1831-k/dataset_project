"""Command router and the stdin -> stdout protocol loop."""

import sys

import journal
import lexer
import metrics
import ops
import registry
import search
from domain import DomainError

STOP_WORDS = ("EXIT", "QUIT")
BOARD_METRICS = ("spend", "util", "funded")


def dispatch(engine, command, tokens):
    """Route one command to operations, report or leaderboard."""
    if command == "REPORT":
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"period"}), ("period",)
        )
        spec = search.parse_period(pairs["period"])
        selected = search.select_entries(engine.registry.entries, spec)
        summary = metrics.summarize(selected, pairs["period"])
        return [metrics.format_report(summary)]
    if command == "LEADERBOARD":
        pairs = lexer.require(
            lexer.parse_pairs(tokens, {"metric", "k"}), ("metric",)
        )
        metric = lexer.decode_choice(pairs["metric"], BOARD_METRICS)
        wanted = lexer.decode_int(pairs["k"], 1, 100) if "k" in pairs else 3
        if metric == "spend":
            rows = search.spend_rows(engine.registry.entries)
            unit = "cents"
        elif metric == "util":
            rows = search.util_rows(engine.registry)
            unit = "bp"
        else:
            rows = search.funded_rows(engine.registry)
            unit = "cents"
        return metrics.format_leaderboard(metric, search.top_k(rows, wanted), unit)
    return engine.apply(command, tokens)


def handle(engine, raw):
    """Process one raw input line; return the lines to emit."""
    try:
        tokens = lexer.tokenize(raw)
    except lexer.LexError as exc:
        return [f"ERR {exc.code}"]
    if tokens is None:
        return []
    command = lexer.command_of(tokens)
    if command in STOP_WORDS:
        return None
    try:
        return dispatch(engine, command, tokens)
    except DomainError as exc:
        return [f"ERR {exc.code}"]
    except lexer.LexError as exc:
        return [f"ERR {exc.code}"]


def run(stream):
    """Read lines until EXIT/QUIT/EOF and print every response."""
    reg = registry.Registry()
    log = journal.JournalLog(reg)
    engine = ops.OperationEngine(reg, log)
    for raw in stream:
        lines = handle(engine, raw)
        if lines is None:
            break
        for line in lines:
            print(line)


def main():
    """Entry point."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
