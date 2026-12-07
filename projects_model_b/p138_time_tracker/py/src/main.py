"""stdin -> stdout line-protocol entry point for the time tracker."""

import sys

from lexer import split_line, decode_command
from registry import TaskRegistry
from journal import JournalLog
from ops import OperationEngine


def run(stream, sink):
    """Consume command lines until EOF or an explicit exit command."""
    registry = TaskRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in stream:
        tokens = split_line(raw_line)
        if tokens is None:
            sink.write("ERR SYNTAX\n")
            continue
        if not tokens:
            continue
        command, args = decode_command(tokens)
        if command in ("EXIT", "QUIT"):
            break
        if not command:
            sink.write("ERR SYNTAX\n")
            continue
        try:
            _ok, lines = engine.handle(command, args)
        except Exception:
            lines = ["ERR INTERNAL"]
        for line in lines:
            sink.write(line + "\n")
    return 0


def main():
    """Run the CLI and always exit zero, including protocol errors."""
    status = run(sys.stdin, sys.stdout)
    return status


if __name__ == "__main__":
    raise SystemExit(main())
