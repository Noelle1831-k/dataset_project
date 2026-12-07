"""Stdin-to-stdout command loop for the photo palette engine."""
import sys

from lexer import LexError, parse_line
from ops import OperationEngine


def run(stdin, stdout):
    """Read protocol lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in stdin:
        try:
            command = parse_line(raw)
            if command is None:
                continue
            if command["verb"] in ("EXIT", "QUIT"):
                break
            for line in engine.dispatch(command):
                print(line, file=stdout)
        except LexError as exc:
            print("ERR " + exc.code, file=stdout)
        except (ValueError, TypeError, OverflowError):
            print("ERR BAD_ARG", file=stdout)
    return 0


def main():
    """Process the standard input stream."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
