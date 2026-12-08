"""Drift Rivals stdin/stdout command router and process entry point."""

import sys

from domain import CARS
from lexer import CommandError, parse_int, split_command
from metrics import format_board, format_stats, summarize
from ops import OperationEngine
from search import leaderboard


def parse_board_options(options):
    """Validate optional filters and return typed leaderboard arguments."""
    allowed = {"top", "car", "min"}
    if set(options) - allowed:
        raise CommandError("ARG")
    top = parse_int(options.get("top", "10"), 1, 100)
    minimum = parse_int(options.get("min", "0"), 0, 1000000000000)
    car = options.get("car")
    if car is not None:
        car = car.upper()
        if car not in CARS:
            raise CommandError("RANGE")
    return top, car, minimum


def dispatch(command, options, engine):
    """Route one parsed command and return output lines."""
    if command == "REGISTER":
        return [engine.register(options)]
    if command == "RUN":
        return [engine.run(options)]
    if command == "UPDATE":
        return [engine.update(options)]
    if command == "REMOVE":
        return [engine.remove(options)]
    if command == "ROLLBACK":
        return [engine.rollback(options)]
    if command == "LEADERBOARD":
        top, car, minimum = parse_board_options(options)
        rows, eligible = leaderboard(engine.registry.rivals, top, car, minimum)
        return format_board(rows, eligible)
    if command == "STATS":
        if options:
            raise CommandError("ARG")
        return [format_stats(summarize(engine.registry))]
    raise CommandError("UNKNOWN_COMMAND")


def execute(line, engine):
    """Execute a line while converting command failures into ERR records."""
    try:
        command, options = split_command(line)
        return dispatch(command, options, engine)
    except CommandError as error:
        return ["ERR " + error.code]


def main():
    """Read commands until EOF or an explicit EXIT/QUIT token."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.upper() in ("EXIT", "QUIT"):
            break
        for output in execute(line, engine):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
