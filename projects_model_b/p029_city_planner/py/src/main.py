"""Command routing and the stdin-to-stdout city planner loop."""

import sys

from journal import JournalLog
from lexer import LexError, parse_line
from ops import OperationEngine
from registry import Registry
from search import run_query


def dispatch(engine, registry, command, fields):
    """Route one parsed command to an operation or reporting action."""
    if command == "INIT":
        return [engine.initialize(fields)]
    if command == "BUILD":
        return [engine.build(fields)]
    if command == "UPGRADE":
        return [engine.upgrade(fields)]
    if command == "DEMOLISH":
        return [engine.demolish(fields)]
    if command == "STEP":
        return [engine.step(fields)]
    if command == "ROLLBACK":
        return [engine.rollback(fields)]
    return run_query(registry, fields)


def run_stream(source):
    """Consume text records until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in source:
        line = raw.strip()
        if not line:
            continue
        try:
            parsed = parse_line(line)
            if parsed is None:
                continue
            command, fields = parsed
            if command in ("EXIT", "QUIT"):
                break
            for output in dispatch(engine, registry, command, fields):
                print(output)
        except LexError as error:
            print("ERR {}".format(error.code))
        except (ValueError, TypeError):
            print("ERR SYNTAX")
    return 0


def main():
    """Process entry point with a guaranteed zero exit status."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
