"""Command router and strict stdin-to-stdout loop for Animation Creator."""

import sys

from journal import JournalLog
from lexer import LexError, decode_args, tokenize
from metrics import leaderboard_lines, report_lines
from ops import OperationEngine
from registry import Repository
from search import filter_lines


def dispatch(command, args, repository, journal, engine):
    """Route one decoded line to a mutation or a read-only service."""
    if command in engine.handlers:
        return engine.execute(command, args)
    if command == "FILTER":
        return filter_lines(repository, args)
    if command == "REPORT":
        return report_lines(repository, args)
    if command == "LEADERBOARD":
        return leaderboard_lines(repository, args)
    raise LexError("UNKNOWN")


def run():
    """Process commands until EOF or an explicit EXIT/QUIT."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            tokens = tokenize(line)
            command = tokens[0].upper()
            args = decode_args(tokens[1:])
            if command in ("EXIT", "QUIT"):
                if args:
                    raise LexError("ARG")
                break
            lines = dispatch(command, args, repository, journal, engine)
            for output in lines:
                print(output)
        except LexError as error:
            print("ERR %s" % error.code)
        except Exception:
            print("ERR INTERNAL")


if __name__ == "__main__":
    run()
