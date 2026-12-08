"""Table-driven stdin/stdout router for the Warzone Sniper engine."""

import sys

import lexer
import metrics
import search
from ops import OperationEngine


def route(engine, line):
    """Execute one parsed command and return lines to print."""
    command = line.command
    if command == "INIT":
        return [engine.initialize(line)]
    if command == "TARGET":
        return [engine.add_target(line)]
    if command == "ENGAGE":
        return [engine.engage(line)]
    if command == "UNDO":
        lexer.require_no_args(line)
        return [engine.undo(line)]
    if command == "FILTER":
        if not engine.mission.initialized:
            raise ValueError("NO_MISSION")
        return search.execute(engine.registry, line)
    if command == "REPORT":
        lexer.require_no_args(line)
        return [engine.report()]
    if command == "STATS":
        lexer.require_no_args(line)
        if not engine.mission.initialized:
            raise ValueError("NO_MISSION")
        return [metrics.summarize(engine.registry)]
    raise ValueError("UNKNOWN_CMD")


def run():
    """Consume the line protocol until EOF or an explicit exit token."""
    engine = OperationEngine()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            line = lexer.parse_line(raw)
            if line is None:
                continue
            if line.command in ("EXIT", "QUIT"):
                lexer.require_no_args(line)
                break
            for output in route(engine, line):
                print(output)
        except lexer.LexError as error:
            print(f"ERR {error.code}")
        except ValueError as error:
            print(f"ERR {error}")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
