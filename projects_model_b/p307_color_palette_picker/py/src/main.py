"""Deterministic stdin-to-stdout command loop for the palette engine."""

import sys

from lexer import parse_command
from ops import OperationEngine, error


def run_stream(stream, out):
    """Consume commands until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw_line in stream:
        line = raw_line.strip()
        if not line:
            continue
        command, args, parse_error = parse_command(line)
        if parse_error is not None:
            out.write("ERR " + parse_error + "\n")
            continue
        if command in ("EXIT", "QUIT"):
            break
        try:
            lines = engine.execute(command, args)
        except (IndexError, ValueError, TypeError):
            lines = error("INTERNAL")
        for line in lines:
            out.write(line + "\n")
    out.flush()
    return 0


def main():
    """CLI entry point; failures remain protocol lines and exit status 0."""
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
