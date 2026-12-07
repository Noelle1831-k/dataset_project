"""stdin -> stdout line-protocol router and CLI loop for BudgetOptimizer."""

import sys

from lexer import LexError, decode
from ops import OperationEngine

EXIT_WORDS = {"EXIT", "QUIT"}


def run(stream, sink):
    """Read commands until EOF or an exit word, writing result lines."""
    engine = OperationEngine()
    for raw in stream:
        stripped = raw.strip()
        if not stripped:
            continue
        try:
            command = decode(stripped)
        except LexError as exc:
            sink.write("ERR " + exc.code + "\n")
            continue
        if command["verb"] in EXIT_WORDS:
            break
        for line in engine.dispatch(command["verb"], command["args"]):
            sink.write(line + "\n")
    return 0


def main():
    """Entry point: always exits with status zero."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
