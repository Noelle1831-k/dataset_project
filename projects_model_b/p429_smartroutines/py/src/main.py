"""Branch router and the stdin -> stdout CLI loop."""

import os
import sys

if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from domain import DomainError
from journal import JournalLog
from lexer import tokenize
from ops import OperationEngine
from registry import Registry

COMMANDS = {
    "ADD": (7, "apply_add"),
    "UPDATE": (5, "apply_update"),
    "PROFILE": (6, "apply_profile"),
    "GEN": (3, "apply_gen"),
    "FILTER": (3, "apply_filter"),
    "LOG": (5, "apply_log"),
    "REPORT": (2, "apply_report"),
    "LEADERBOARD": (2, "apply_leaderboard"),
    "ROLLBACK": (2, "apply_rollback"),
}

STOP_WORDS = ("EXIT", "QUIT")


def emit(line):
    sys.stdout.write(line + "\n")


def run_stream(lines, out=emit):
    """Execute the protocol until EXIT/QUIT or EOF; always returns 0."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog(registry))
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        verb = tokens[0].upper()
        if verb in STOP_WORDS:
            break
        spec = COMMANDS.get(verb)
        if spec is None:
            out("ERR UNKNOWN")
            continue
        arity, method = spec
        if len(tokens) != arity:
            out("ERR SYNTAX")
            continue
        try:
            handler = getattr(engine, method)
            for line in handler(tokens[1:]):
                out(line)
        except DomainError as err:
            out("ERR %s" % err.code)
    return 0


def main():
    sys.exit(run_stream(sys.stdin))


if __name__ == "__main__":
    main()
