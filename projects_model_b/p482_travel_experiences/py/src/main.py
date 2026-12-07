"""Command router and stdin -> stdout session loop."""

import sys

from lexer import LexError, tokenize
from metrics import render_report
from ops import OperationEngine
from search import render_filter, render_leaderboard

EXIT_WORDS = ("EXIT", "QUIT")


class Router:
    """Dispatches tokenized lines to the mutation engine, search or metrics."""

    def __init__(self):
        self.engine = OperationEngine()

    def dispatch(self, line):
        """Return output lines for one raw input line, raising LexError on faults."""
        command, fields = tokenize(line)
        if self.engine.handles(command):
            return self.engine.execute(command, fields)
        entries = self.engine.repo.entries()
        if command == "FILTER":
            return render_filter(entries, fields)
        if command == "LEADERBOARD":
            return render_leaderboard(entries, fields)
        if command == "REPORT":
            if fields:
                raise LexError("EXTRA_ARG")
            return render_report(entries)
        raise LexError("UNKNOWN_CMD")


def run(stream):
    """Consume lines until EOF or an explicit exit word."""
    router = Router()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        if line.split()[0].upper() in EXIT_WORDS:
            break
        try:
            for out in router.dispatch(line):
                print(out)
        except LexError as err:
            print("ERR %s" % err.code)


def main():
    """Bind standard input to the deterministic engine."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
