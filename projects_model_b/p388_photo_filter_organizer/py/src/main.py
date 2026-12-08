"""Command router and stdin -> stdout line loop for the filter organizer."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from lexer import LexError, parse_line
from metrics import render_inspect, render_report
from ops import apply_register, apply_remove, apply_rollback, apply_update
from registry import Registry
from journal import JournalLog
from search import apply_filter, apply_leaderboard

EXIT_WORDS = ("EXIT", "QUIT", "EOF")


class Engine:
    """Wires the registry, journal and command table into one session."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def handle(self, verb, fields):
        """Dispatch one already-tokenized command, returning output lines."""
        if verb == "REGISTER":
            return apply_register(self.registry, self.journal, fields)
        if verb == "UPDATE":
            return apply_update(self.registry, self.journal, fields)
        if verb == "REMOVE":
            return apply_remove(self.registry, self.journal, fields)
        if verb == "ROLLBACK":
            return apply_rollback(self.registry, self.journal, fields)
        if verb == "FILTER":
            return apply_filter(self.registry, fields)
        if verb == "LEADERBOARD":
            return apply_leaderboard(self.registry, fields)
        if verb == "REPORT":
            return render_report(self.registry)
        if verb == "INSPECT":
            return self.inspect(fields)
        raise LexError("BAD_COMMAND")

    def inspect(self, fields):
        """Resolve one identifier and render its detail block."""
        fid = fields.get("id", "")
        record = self.registry.get(fid)
        if record is None:
            raise LexError("NOT_FOUND")
        return render_inspect(record)


def process(engine, line):
    """Process a single raw line, returning (lines, stop_flag)."""
    if not line.strip():
        return [], False
    try:
        verb, fields = parse_line(line)
    except LexError as err:
        return ["ERR %s" % err.code], False
    if verb in EXIT_WORDS:
        return [], True
    try:
        return engine.handle(verb, fields), False
    except LexError as err:
        return ["ERR %s" % err.code], False


def main():
    """Read commands until EOF or an exit verb, flushing each block."""
    engine = Engine()
    for raw in sys.stdin:
        lines, stop = process(engine, raw.rstrip("\n"))
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
