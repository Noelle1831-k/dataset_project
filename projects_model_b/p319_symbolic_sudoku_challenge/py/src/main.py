"""stdin-to-stdout command loop for the Symbolic Sudoku engine."""

import sys

from lexer import LexError, parse_request
from ops import OperationEngine, OperationError


def dispatch(engine, request):
    """Route one parsed request to its stateful operation."""
    command = request["command"]
    args = request["args"]
    handlers = {
        "INIT": engine.init,
        "PLACE": engine.place,
        "REMOVE": engine.remove,
        "HINT": engine.hint,
        "UNDO": engine.undo,
        "CHECK": engine.check,
        "STATS": engine.stats,
    }
    return handlers[command](args)


def run(stdin, stdout):
    """Process lines until EOF or an explicit QUIT/EXIT."""
    engine = OperationEngine()
    for line in stdin:
        if not line.strip():
            continue
        try:
            request = parse_request(line)
            if request["command"] in ("QUIT", "EXIT"):
                break
            stdout.write(dispatch(engine, request) + "\n")
        except LexError as exc:
            stdout.write(exc.code + "\n")
        except OperationError as exc:
            stdout.write(exc.code + "\n")
    return 0


def main():
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
