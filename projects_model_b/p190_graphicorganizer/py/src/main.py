"""Command dispatcher and stdin-to-stdout protocol loop."""
import sys

from lexer import CliError, parse_line
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import query
from metrics import compute_stats, format_element, format_rollback, require_stat_fields

EXIT_COMMANDS = ("EXIT", "QUIT")


def dispatch(engine, command, fields):
    """Execute one command and return (output lines, should_stop)."""
    if command in EXIT_COMMANDS:
        if fields:
            raise CliError("ARG")
        return [], True
    if command == "GRID":
        grid = engine.set_grid(fields)
        return ["OK GRID cols={} rows={} cell={} gap={}".format(
            grid.cols, grid.rows, grid.cell, grid.gap)], False
    if command == "ADD":
        element_id = engine.add(fields)
        return ["OK ADD id={}".format(element_id)], False
    if command == "UPDATE":
        element_id = engine.update(fields)
        return ["OK UPDATE id={}".format(element_id)], False
    if command == "REMOVE":
        element_id = engine.remove(fields)
        return ["OK REMOVE id={}".format(element_id)], False
    if command == "ROLLBACK":
        applied, depth = engine.rollback(fields)
        return [format_rollback(applied, depth)], False
    if command == "FILTER":
        matches = query(engine.registry, fields)
        if not matches:
            return ["NONE"], False
        return [format_element(entry) for entry in matches], False
    if command == "STATS":
        require_stat_fields(fields)
        return compute_stats(engine.registry, engine.grid), False
    raise CliError("UNKNOWN")


def run(stream):
    """Consume commands line by line, isolating every recoverable error."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stream:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, fields = parsed
            lines, should_stop = dispatch(engine, command, fields)
            for line in lines:
                print(line)
            if should_stop:
                break
        except CliError as error:
            print("ERR {}".format(error.code))
    return 0


if __name__ == "__main__":
    raise SystemExit(run(sys.stdin))
