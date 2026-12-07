"""CustomFit stdin-to-stdout command loop."""

import sys

from lexer import tokenize_line
from ops import OperationEngine


def run_stream(stream):
    engine = OperationEngine()
    for raw in stream:
        kind, command, args, code = tokenize_line(raw)
        if kind == "blank":
            continue
        if kind == "error":
            print("ERR " + code)
            continue
        if command in ("EXIT", "QUIT"):
            return 0
        for line in engine.execute(command, args):
            print(line)
    return 0


def main():
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
