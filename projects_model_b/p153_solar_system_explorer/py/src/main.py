"""Solar System Explorer command router and stdin/stdout loop."""

import sys

from journal import JournalLog
from lexer import CliError, parse_line
from ops import OperationEngine
from registry import Registry
from search import filter_command, leaderboard_command


def dispatch(command, args, engine, registry):
    """Route one parsed command and return either output lines or a stop flag."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise CliError("ERR SYNTAX")
        return [], True
    if command == "REGISTER":
        return [engine.register(args)], False
    if command == "UPDATE":
        return [engine.update(args)], False
    if command == "REMOVE":
        return [engine.remove(args)], False
    if command == "INSPECT":
        return [engine.inspect(args)], False
    if command == "FILTER":
        return filter_command(registry, args), False
    if command == "LEADERBOARD":
        return leaderboard_command(registry, args), False
    if command == "ROLLBACK":
        return [engine.rollback(args)], False
    raise CliError("ERR SYNTAX")


def run(stream=sys.stdin):
    """Consume protocol lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog(1024)
    engine = OperationEngine(registry, journal)
    for raw in stream:
        try:
            command, args = parse_line(raw)
            if command is None:
                continue
            lines, stop = dispatch(command, args, engine, registry)
            for line in lines:
                print(line)
            if stop:
                return
        except CliError as error:
            print(error.code)


if __name__ == "__main__":
    run()
