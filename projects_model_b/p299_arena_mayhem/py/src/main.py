"""Arena Mayhem stdin-to-stdout command loop."""

import sys

from journal import Journal
from lexer import ParseError, ensure_opts, parse_line
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import SearchEngine


def dispatch(command, opts, engine, search, metrics):
    """Route one parsed command to its module and return output lines."""
    if command == "REGISTER":
        return [engine.register(opts)]
    if command == "ACT":
        return [engine.act(opts)]
    if command == "UPGRADE":
        return [engine.upgrade(opts)]
    if command == "ROLLBACK":
        return [engine.rollback(opts)]
    if command == "FILTER":
        return search.filtered(opts)
    if command == "LEADERBOARD":
        return search.leaderboard(opts)
    if command == "REPORT":
        ensure_opts(opts, ())
        return [metrics.report(engine.tick)]
    raise ParseError("SYNTAX")


def run(stream):
    """Consume the protocol until EOF and keep recoverable errors non-fatal."""
    registry = Registry()
    engine = OperationEngine(registry, Journal())
    search = SearchEngine(registry)
    metrics = MetricsCalculator(registry)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            parsed = parse_line(line)
            if parsed is None:
                continue
            command, opts = parsed
            if command in ("EXIT", "QUIT"):
                if opts:
                    raise ParseError("ARG")
                break
            lines = dispatch(command, opts, engine, search, metrics)
            for output in lines:
                print(output)
        except ParseError as error:
            print("ERR {}".format(error.code))


def main():
    """CLI entry point."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
