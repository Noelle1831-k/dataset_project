"""Table-driven stdin -> stdout loop for the Decorator engine."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import lexer
from journal import JournalLog
from ops import OperationEngine
from registry import Registry

STOP_WORDS = ("EXIT", "QUIT")


def format_reply(status, lines):
    """Translate an engine status into printable output lines."""
    if status not in ("OK", "EMPTY"):
        return ["ERR " + status]
    return lines


def serve(stream, out):
    """Read protocol lines until EOF or an explicit stop word."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stream:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() in STOP_WORDS:
            break
        status, lines = engine.run(raw)
        for line in format_reply(status, lines):
            out.write(line + "\n")
    out.flush()


def main():
    """Entry point preserving a zero exit status after graceful stops."""
    serve(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main())
