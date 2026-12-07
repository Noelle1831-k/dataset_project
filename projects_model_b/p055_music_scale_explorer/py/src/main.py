"""Canonical stdin-to-stdout loop for the symbolic scale engine."""

import sys

from lexer import tokenize
from ops import OperationEngine


STOP_COMMANDS = ("EXIT", "QUIT")


def run(input_stream, output_stream):
    """Consume commands until EOF or an explicit clean stop."""
    engine = OperationEngine()
    for raw_line in input_stream:
        line = raw_line.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if not tokens:
            continue
        command = tokens[0]
        args = tokens[1:]
        if command in STOP_COMMANDS:
            if args:
                output_stream.write("ERR ARG\n")
                continue
            return 0
        try:
            lines = engine.execute(command, args)
        except Exception:
            lines = ["ERR INTERNAL"]
        for line in lines:
            output_stream.write(line + "\n")
    return 0


def main():
    """CLI entry point; always exits cleanly."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
