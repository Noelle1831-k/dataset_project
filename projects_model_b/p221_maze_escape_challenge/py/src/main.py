"""Command router and deterministic stdin-to-stdout session loop."""

import sys

from domain import ACTIVE, ESCAPED, EXHAUSTED
from journal import JournalLog
from lexer import LexError, parse_cell, parse_direction, parse_int, require_keys, tokenize
from ops import OperationEngine
from registry import RunRegistry


def parse_run_id(value):
    """Decode the bounded numeric run identifier used by every run command."""
    return parse_int(value, 1, 100000000)


def dispatch(command, fields, engine):
    """Validate fields and route one command to the operation engine."""
    if command == "INIT":
        require_keys(fields, ("level", "budget"))
        return engine.init(parse_int(fields["level"], 1, 20),
                           parse_int(fields["budget"], 40, 2000))
    if command == "MOVE":
        require_keys(fields, ("run", "dir"))
        return engine.move(parse_run_id(fields["run"]),
                           parse_direction(fields["dir"]))
    if command == "UNDO":
        require_keys(fields, ("run", "count"))
        return engine.undo(parse_run_id(fields["run"]),
                           parse_int(fields["count"], 1, 100))
    if command == "INSPECT":
        require_keys(fields, ("run",), ("cell",))
        run_id = parse_run_id(fields["run"])
        cell = None
        if "cell" in fields:
            run = engine.registry.get(run_id)
            if run is None:
                raise LexError("NOT_FOUND")
            cell = parse_cell(fields["cell"], run.height, run.width)
        return engine.inspect(run_id, cell)
    if command == "SCORE":
        require_keys(fields, ("run",))
        return engine.score(parse_run_id(fields["run"]))
    if command == "STATS":
        require_keys(fields, ())
        return engine.stats()
    raise LexError("UNKNOWN_CMD")


def run_cli(stream):
    """Consume commands until EOF or EXIT while containing every error."""
    registry = RunRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in stream:
        line = raw_line.strip()
        if not line:
            continue
        try:
            command, fields = tokenize(line)
            if command == "EXIT":
                require_keys(fields, ())
                print("BYE")
                return 0
            print(dispatch(command, fields, engine))
        except LexError as error:
            print("ERR " + error.code)
        except (KeyError, ValueError, IndexError, TypeError):
            print("ERR INTERNAL")
    return 0


def main():
    """Start the synchronous CLI engine."""
    return run_cli(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
