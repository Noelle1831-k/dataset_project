"""StaffEfficiency stdin/stdout command router."""

import sys

from journal import JournalLog
from lexer import COMMANDS, EXITS, command_of, split_line
from metrics import report
from ops import OperationEngine
from registry import Registry
from search import filter_employees


def route(tokens, engine, registry):
    """Evaluate one tokenized line; return (should_stop, output_lines)."""
    command = command_of(tokens)
    if command is None:
        return False, []
    if command in EXITS:
        return True, []
    if command not in COMMANDS:
        return False, ["ERR COMMAND"]
    args = tokens[1:]
    if command == "FILTER":
        return False, filter_employees(registry, args)
    if command == "REPORT":
        return False, [report(registry, args)]
    return False, [engine.apply(command, args)]


def run(lines):
    """Process protocol lines with shared repository and journal state."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for line in lines:
        tokens = split_line(line)
        if not tokens:
            continue
        should_stop, output = route(tokens, engine, registry)
        for text in output:
            print(text)
        if should_stop:
            break
    return 0


def main():
    """Entry point for the deterministic protocol engine."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
