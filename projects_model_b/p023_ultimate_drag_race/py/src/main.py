"""Command router and stdin->stdout loop for the drag-race engine."""

import sys

from journal import Journal
from lexer import COMMANDS, parse_fields, tokenize
from ops import OperationEngine
from registry import Registry


def build_engine():
    """Compose registry, journal and mutable world state."""
    registry = Registry()
    journal = Journal()
    state = {"initialized": False, "track": 0}
    engine = OperationEngine(registry, journal, state)
    return engine, registry, state


def main():
    """Read commands until EOF/EXIT, printing one canonical answer block."""
    engine, _registry, state = build_engine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        command = tokens[0]
        if command not in COMMANDS:
            print("ERR UNKNOWN_CMD")
            continue
        if command == "EXIT":
            if len(tokens) > 1:
                print("ERR SYNTAX")
                continue
            break
        fields, err = parse_fields(tokens[1:])
        if err is not None:
            print("ERR " + err)
            continue
        if command != "INIT" and not state["initialized"]:
            print("ERR NO_INIT")
            continue
        for line_out in engine.execute(command, fields):
            print(line_out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
