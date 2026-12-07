"""ThreatInspector stdin-to-stdout command router."""

import sys

from lexer import LexError, enforce_arity, parse_line
from ops import OperationEngine
from search import filter_records, leaderboard
from metrics import MetricsCalculator


def dispatch(engine, command, args):
    """Route one parsed command to a handler, returning (lines, stop)."""
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return filter_records(engine.registry, args), False
    if command == "LEADERBOARD":
        return leaderboard(engine.registry, args), False
    if command == "REPORT":
        enforce_arity(command, args)
        return MetricsCalculator(engine.registry).render(), False
    if command in ("EXIT", "QUIT"):
        enforce_arity(command, args)
        return [], True
    return ["ERR UNKNOWN"], False


def run(lines):
    """Execute every input line and print blocks without buffering surprises."""
    engine = OperationEngine()
    for raw in lines:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, args = parsed
            output, stop = dispatch(engine, command, args)
            for line in output:
                print(line)
            if stop:
                break
        except LexError as exc:
            print("ERR " + exc.code)
        except (ValueError, OverflowError):
            print("ERR INTERNAL")
    return 0


def main():
    """Read the complete protocol stream from standard input."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
