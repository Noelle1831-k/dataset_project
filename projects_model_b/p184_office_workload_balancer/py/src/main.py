"""Table-driven stdin to stdout command loop for the OWB engine."""

import sys

from journal import JournalLog
from lexer import CommandError, as_int, reject_extra, tokenize
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import apply_filter, run_leaderboard


def execute(engine, journal, metrics, registry, command, args):
    """Route one command through a single explicit dispatch table."""
    if command == "REGISTER":
        return engine.register(args)
    if command == "ASSIGN":
        return engine.assign(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "FILTER":
        return apply_filter(registry, args, metrics.employee_line)
    if command == "LEADERBOARD":
        return run_leaderboard(registry, args, metrics)
    if command == "ROLLBACK":
        reject_extra(args, ("steps",))
        if "steps" not in args:
            raise CommandError("SYNTAX")
        return journal.rollback(registry, as_int(args["steps"], 1, 1000))
    raise CommandError("SYNTAX")


def run(lines):
    """Consume every input line and emit exactly one response group per command."""
    registry = Registry()
    journal = JournalLog()
    metrics = MetricsCalculator()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        if not raw.strip():
            continue
        try:
            parsed = tokenize(raw)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                if args:
                    raise CommandError("SYNTAX")
                break
            for line in execute(engine, journal, metrics, registry, command, args):
                print(line)
        except CommandError as error:
            print(f"ERR {error.code}")


def main():
    """Read standard input until EOF and keep invalid commands non-fatal."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
