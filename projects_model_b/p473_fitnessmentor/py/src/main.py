"""Branching command router and stdin-to-stdout engine loop."""

import sys

from domain import METRICS
from journal import JournalLog
from lexer import ParseError, as_choice, as_int, require_keys, tokenize
from metrics import leaderboard_lines, report_lines
from ops import DomainError, add_exercise, log_session, plan, register
from registry import Registry
import search


def handle_line(command, args, registry, journal):
    """Route one parsed command and return its output lines."""
    if command == "REGISTER":
        return register(registry, journal, args)
    if command == "ADDEX":
        return add_exercise(registry, journal, args)
    if command == "PLAN":
        return plan(registry, args)
    if command == "LOG":
        return log_session(registry, journal, args)
    if command == "REPORT":
        require_keys(args, ("user",))
        profile = registry.get_profile(args["user"])
        if profile is None:
            raise DomainError("NOT_FOUND")
        return report_lines(profile)
    if command == "LEADERBOARD":
        require_keys(args, ("metric", "limit"))
        metric = as_choice(args, "metric", METRICS)
        limit = as_int(args, "limit", 1, 20)
        rows = search.leaderboard(registry, metric, limit)
        return leaderboard_lines(metric, rows)
    if command == "ROLLBACK":
        require_keys(args, ("steps",))
        steps = as_int(args, "steps", 1, 100)
        restored = journal.rollback(registry, steps)
        return ["OK ROLLBACK steps={} restored={}".format(steps, restored)]
    raise DomainError("COMMAND")


def run_engine(stream):
    """Consume commands until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    for raw in stream:
        try:
            command, args = tokenize(raw)
            if not command:
                continue
            if command in ("EXIT", "QUIT"):
                if args:
                    raise ParseError("ARGS")
                break
            lines = handle_line(command, args, registry, journal)
            for line in lines:
                print(line)
        except (ParseError, DomainError) as failure:
            print("ERR {}".format(failure.code))
    return 0


def main():
    """Run the engine against standard input."""
    return run_engine(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
