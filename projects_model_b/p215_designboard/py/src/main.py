"""Table-driven command router and stdin -> stdout protocol loop."""

import sys

from lexer import LexError, tokenize
from ops import OperationEngine

STOP_WORDS = ("EXIT", "QUIT")


def process_line(engine, raw, out):
    """Handle one raw line, always emitting at most one error marker."""
    try:
        parsed = tokenize(raw)
    except LexError as error:
        out.write("ERR %s\n" % error.code)
        return True
    if parsed is None:
        return True
    cmd, pairs = parsed
    if cmd in STOP_WORDS:
        return False
    try:
        for line in engine.execute(cmd, pairs):
            out.write(line + "\n")
    except LexError as error:
        out.write("ERR %s\n" % error.code)
    except Exception:
        out.write("ERR INTERNAL\n")
    return True


def run(stream, out):
    """Drain the stream until EOF or an explicit stop word."""
    engine = OperationEngine()
    keep_going = True
    while keep_going:
        raw = stream.readline()
        if raw == "":
            break
        keep_going = process_line(engine, raw, out)
    return 0


def main():
    """Entry point: exit status is always 0, even for rejected input."""
    run(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main())
