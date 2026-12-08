"""Table-driven command router and the stdin -> stdout engine loop."""

import sys

import lexer
import metrics
import search
from ops import OperationEngine

MUTATORS = ("REGISTER", "UPDATE", "REMOVE", "ROLLBACK")
STOP_WORDS = ("EXIT", "QUIT")


def run_filter(engine, pairs):
    """Evaluate FILTER and render the limited result page."""
    query = search.parse_filter(pairs)
    matched = search.apply_filter(engine.registry.all_flows(), query)
    total = len(matched)
    shown = matched if query["limit"] is None else matched[:query["limit"]]
    lines = [metrics.render_flow(flow) for flow in shown]
    lines.append("TOTAL matched=%d shown=%d" % (total, len(shown)))
    return lines


def run_leaderboard(engine, pairs):
    """Rank the top-K flows and render their positions."""
    lexer.require_keys(pairs, ("k",))
    limit = lexer.parse_int(pairs["k"], 1, 100)
    ranked = search.leaderboard(engine.registry.all_flows(), limit)
    lines = [metrics.render_rank(index + 1, flow) for index, flow in enumerate(ranked)]
    lines.append("TOTAL ranked=%d" % len(ranked))
    return lines


def dispatch(engine, line):
    """Route one raw line; returns (output lines, stop flag)."""
    tokens = lexer.split_tokens(line)
    if not tokens:
        return [], False
    name = tokens[0].upper()
    pairs = lexer.parse_pairs(tokens[1:])
    if name in STOP_WORDS:
        lexer.require_keys(pairs, ())
        return [], True
    if name in MUTATORS:
        return getattr(engine, name.lower())(pairs), False
    if name == "FILTER":
        return run_filter(engine, pairs), False
    if name == "LEADERBOARD":
        return run_leaderboard(engine, pairs), False
    if name == "REPORT":
        lexer.require_keys(pairs, ())
        stats = metrics.compute_stats(engine.registry.all_flows())
        return [metrics.render_report(stats)], False
    raise lexer.LexError("UNKNOWN_CMD")


def main():
    """Consume stdin until EOF or EXIT, always returning status 0."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            lines, stop = dispatch(engine, raw)
        except lexer.LexError as error:
            print("ERR %s" % error.code)
            continue
        for line in lines:
            print(line)
        if stop:
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
