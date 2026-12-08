"""Command router and stdin-to-stdout loop for the stat tracker."""

import sys

from journal import JournalLog
from lexer import ParseError, tokenize
from ops import OperationEngine
from registry import Registry
import search
import metrics


def dispatch(command, args, engine, registry):
    """Route one parsed command to the matching domain service."""
    if command == "REGISTER":
        return engine.register(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "RECORD":
        return engine.record(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "FILTER":
        shown, matched = search.filter_players(registry.all_players(), args)
        lines = ["OK FILTER matched=%d shown=%d" % (len(matched), len(shown))]
        for player in shown:
            lines.append(metrics.format_player(player))
        lines.append(metrics.format_summary(metrics.summarize(matched)))
        return lines
    if command == "LEADERBOARD":
        shown, pool, metric = search.build_leaderboard(registry.all_players(), args)
        lines = ["OK LEADERBOARD metric=%s count=%d" % (metric, len(shown))]
        for index, player in enumerate(shown, 1):
            lines.append(metrics.format_rank(index, player, metric))
        lines.append(metrics.format_summary(metrics.summarize(pool)))
        return lines
    raise ParseError("UNKNOWN_CMD")


def run(lines):
    """Process an iterable of protocol lines until EOF or an exit verb."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        try:
            command, args = tokenize(line)
            if command in ("EXIT", "QUIT"):
                break
            output = dispatch(command, args, engine, registry)
        except ParseError as error:
            print("ERR %s" % error.code)
            continue
        for rendered in output:
            print(rendered)


def main():
    """Run the pure stdin/stdout CLI entry point."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
