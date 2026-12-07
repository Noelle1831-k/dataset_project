"""Command table router and the stdin -> stdout protocol loop."""

import sys

from lexer import LexError, decode_id, parse_pairs, require_keys, tokenize
from ops import OperationEngine
from search import leaderboard, parse_filter, parse_leaderboard, render_filter, select
from metrics import render_report, summarize


def handle_filter(engine, pairs):
    """Apply conjunctive predicates and render the matching block."""
    chosen = select(engine.registry, parse_filter(pairs, engine.clock), engine.clock)
    return render_filter(chosen, engine.clock)


def handle_leaderboard(engine, pairs):
    """Render the top-K ranking for the requested metric."""
    rank, sort_key = parse_leaderboard(pairs)
    return leaderboard(engine.registry, rank, sort_key)


def handle_report(engine, pairs):
    """Aggregate a REPORT over every resident stack."""
    if pairs:
        raise LexError("SYNTAX")
    summary = summarize(engine.registry.ordered(), engine.clock)
    if summary is None:
        raise LexError("EMPTY")
    return [render_report(summary)]


def handle_inspect(engine, pairs):
    """Render one stack by id, including its derived worth."""
    require_keys(pairs, ("id",))
    for key in pairs:
        if key != "id":
            raise LexError("BAD_ARG")
    item_id = decode_id(pairs["id"])
    item = engine.registry.get(item_id)
    if item is None:
        raise LexError("NOT_FOUND")
    return ["OK INSPECT %s total=%d" % (item.describe(engine.clock), item.total())]


def build_router(engine):
    """Bind every command word to its engine-bound handler."""
    return {
        "REGISTER": lambda pairs: [engine.register(pairs)],
        "UPDATE": lambda pairs: [engine.update(pairs)],
        "REMOVE": lambda pairs: [engine.remove(pairs)],
        "TICK": lambda pairs: [engine.tick(pairs)],
        "ROLLBACK": lambda pairs: [engine.rollback(pairs)],
        "FILTER": lambda pairs: handle_filter(engine, pairs),
        "LEADERBOARD": lambda pairs: handle_leaderboard(engine, pairs),
        "REPORT": lambda pairs: handle_report(engine, pairs),
        "INSPECT": lambda pairs: handle_inspect(engine, pairs),
    }


def run_stream(lines, out):
    """Drive one engine over an iterable of raw lines; returns the exit code."""
    engine = OperationEngine()
    router = build_router(engine)
    for raw in lines:
        tokens = tokenize(raw)
        if tokens is None:
            continue
        word = tokens[0].upper()
        if word in ("EXIT", "QUIT"):
            return 0
        handler = router.get(word)
        if handler is None:
            out.write("ERR UNKNOWN_CMD\n")
            continue
        try:
            pairs = parse_pairs(tokens[1:])
            rendered = handler(pairs)
        except LexError as failure:
            out.write("ERR %s\n" % failure)
            continue
        for line in rendered:
            out.write(line + "\n")
    return 0


def main():
    """Entry point: consume stdin, emit stdout, always exit 0."""
    code = run_stream(sys.stdin, sys.stdout)
    return code


if __name__ == "__main__":
    sys.exit(main())
