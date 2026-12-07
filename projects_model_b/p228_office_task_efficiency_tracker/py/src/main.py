"""Command router and the stdin -> stdout line protocol loop."""
import sys

from journal import JournalLog
from lexer import ParseError, tokenize_line
from metrics import run_report
from ops import OperationEngine
from registry import Registry
from search import run_filter

EXIT_WORDS = ("EXIT", "QUIT")


class Router:
    """Maps command names onto handlers sharing one engine state."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)
        self.table = {
            "ADD": self.engine.op_add,
            "LOG": self.engine.op_log,
            "DONE": self.engine.op_done,
            "REMOVE": self.engine.op_remove,
            "ROLLBACK": self.engine.op_rollback,
            "FILTER": lambda fields: run_filter(self.registry, fields),
            "REPORT": lambda fields: run_report(self.registry, fields),
        }

    def handle(self, line):
        """Decode one line and return (output lines, keep going)."""
        command, fields = tokenize_line(line)
        if command in EXIT_WORDS:
            return [], False
        handler = self.table.get(command)
        if handler is None:
            return ["ERR UNKNOWN"], True
        try:
            outcome = handler(fields)
        except ParseError as exc:
            return ["ERR " + exc.code], True
        return outcome.lines, True


def run(lines, sink):
    """Drive the router over an iterable of input lines."""
    router = Router()
    written = 0
    for raw in lines:
        text = raw.strip()
        if not text:
            continue
        try:
            out, keep_going = router.handle(text)
        except ParseError as exc:
            out, keep_going = ["ERR " + exc.code], True
        for line in out:
            sink(line)
            written += 1
        if not keep_going:
            break
    return written


def main():
    """Read stdin line by line, printing each deterministic result."""
    run(sys.stdin, print)
    sys.stdout.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
