"""Command router and stdin-to-stdout line-protocol loop."""

import sys

from journal import Journal
from lexer import LineError, MUTATING, split_command
from metrics import summary_lines
from ops import OperationEngine
from registry import Registry
from search import filter_lines, leaderboard_lines


def dispatch(command, args, operations, registry):
    """Route one parsed command to its domain service."""
    if command in MUTATING:
        return operations.handle(command, args)
    if command == "ROLLBACK":
        return operations.handle(command, args)
    if command == "FILTER":
        return filter_lines(registry, args)
    if command == "SUMMARY":
        return summary_lines(registry, args)
    return leaderboard_lines(registry, args)


def run():
    """Consume stdin lines, emitting one deterministic response per command."""
    registry = Registry()
    journal = Journal()
    operations = OperationEngine(registry, journal)
    for raw in sys.stdin:
        try:
            parsed = split_command(raw)
            if parsed is None:
                continue
            command, args = parsed["cmd"], parsed["args"]
            if command == "EXIT":
                if args:
                    raise LineError("SYNTAX")
                break
            for line in dispatch(command, args, operations, registry):
                print(line)
        except LineError as error:
            print("ERR %s" % error.code)
    return 0


if __name__ == "__main__":
    sys.exit(run())
