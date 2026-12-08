"""Branch command router and stdin -> stdout line-protocol loop."""

import sys

from journal import JournalLog
from lexer import split_command, tokenize
from ops import OperationEngine
from registry import Registry


def build_engine():
    """Compose the registry, journal and operation engine."""
    registry = Registry()
    journal = JournalLog()
    return OperationEngine(registry, journal)


def dispatch(engine, raw):
    """Decode one raw line and run it; blank lines produce nothing."""
    tokens = tokenize(raw)
    if not tokens:
        return [], False
    command, arguments = split_command(tokens)
    return engine.execute(command, arguments)


def run(stream):
    """Consume the stream, printing each command's lines, until stop or EOF."""
    engine = build_engine()
    for raw in stream:
        lines, stop = dispatch(engine, raw)
        for line in lines:
            sys.stdout.write(line + "\n")
        sys.stdout.flush()
        if stop:
            return 0
    return 0


def main():
    """CLI entry point: always exit 0, even after malformed input."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
