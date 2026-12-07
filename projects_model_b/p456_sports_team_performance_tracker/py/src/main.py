"""Table-driven command router and stdin/stdout session loop."""

import sys

from lexer import TokenError, tokenize
from registry import Registry
from journal import JournalLog
import ops
import search
import metrics


def dispatch(command, args, registry, journal):
    """Return (lines, stop); protocol failures stay inside this function."""
    if command == "REGISTER":
        return [ops.register(registry, journal, args)], False
    if command == "AMEND":
        return [ops.amend(registry, journal, args)], False
    if command == "RECORD":
        return [ops.record(registry, journal, args)], False
    if command == "REPORT":
        return metrics.report(registry, args), False
    if command == "FILTER":
        return search.filter_teams(registry, args), False
    if command == "LEADERBOARD":
        return search.leaderboard(registry, args), False
    if command == "ROLLBACK":
        return [ops.rollback(registry, journal, args)], False
    if command in ("EXIT", "QUIT"):
        for key in args:
            raise TokenError("ARG", key)
        return [], True
    raise TokenError("UNKNOWN", "cmd=" + command)


def main():
    registry = Registry()
    journal = JournalLog()
    for raw in sys.stdin:
        try:
            parsed = tokenize(raw)
            if parsed is None:
                continue
            command, args = parsed
            lines, stop = dispatch(command, args, registry, journal)
            for line in lines:
                print(line)
            if stop:
                break
        except TokenError as error:
            suffix = " " + error.detail if error.detail else ""
            print("ERR %s%s" % (error.code, suffix))
    return 0


if __name__ == "__main__":
    sys.exit(main())
