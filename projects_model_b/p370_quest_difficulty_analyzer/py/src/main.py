"""Command router and stdin-to-stdout loop for the quest engine."""

import sys

from domain import DomainError
from lexer import SyntaxErrorLine, decode_command
from ops import OperationEngine

EXIT_WORDS = ("EXIT", "QUIT")

def dispatch(engine, command, fields):
    """Route one decoded command to its domain operation."""
    if command == "REGISTER":
        return engine.register(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "FILTER":
        return engine.apply_filter(fields)
    if command == "LEADERBOARD":
        return engine.leaderboard(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    return ["ERR SYNTAX"]

def process_line(engine, line):
    """Decode and execute a line, converting failures to canonical errors."""
    try:
        command, fields = decode_command(line)
        if not command:
            return None
        if command in EXIT_WORDS:
            if fields:
                return (["ERR SYNTAX"], True)
            return ([], True)
        return (dispatch(engine, command, fields), False)
    except SyntaxErrorLine:
        return (["ERR SYNTAX"], False)
    except DomainError as error:
        return ([f"ERR {error.code}"], False)
    except ValueError:
        return (["ERR BAD_ARG"], False)

def main():
    """Consume commands until EOF or an explicit exit command."""
    engine = OperationEngine()
    for line in sys.stdin:
        result = process_line(engine, line)
        if result is None:
            continue
        lines, stop = result
        for output in lines:
            print(output)
        if stop:
            break
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
