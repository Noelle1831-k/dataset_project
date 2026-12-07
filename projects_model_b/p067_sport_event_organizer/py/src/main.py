"""stdin -> stdout router loop for the sport event organiser."""

import sys

from journal import JournalLog
from lexer import split_command, split_tokens
from ops import OperationEngine
from registry import Registry


def run(stream):
    """Consume protocol lines and return every emitted output line."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    emitted = []
    for raw in stream:
        tokens = split_tokens(raw)
        if not tokens:
            continue
        command, pairs = split_command(tokens)
        if command in ("EXIT", "QUIT"):
            break
        emitted.extend(engine.execute(command, pairs))
    return emitted


def main():
    """Entry point: buffer output, then write it once."""
    lines = run(sys.stdin)
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
