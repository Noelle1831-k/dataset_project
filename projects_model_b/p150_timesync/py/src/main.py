"""TimeSync stdin/stdout command router and protocol loop."""

import sys

from lexer import parse_int, tokenize
from metrics import compute, render_leaderboard, render_report, render_rows
from ops import OperationEngine
from search import filtered, leaderboard, parse_filters


def emit_result(code, line):
    """Print either an engine confirmation or a stable error token."""
    print(code if code is not None else line)


def handle(tokens, engine):
    """Dispatch one tokenized command and return True when the loop stops."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        print("BYE")
        return True
    if command == "REGISTER":
        emit_result(*engine.register(args))
    elif command == "UPDATE":
        emit_result(*engine.update(args))
    elif command == "REMOVE":
        emit_result(*engine.remove(args))
    elif command == "ROLLBACK":
        emit_result(*engine.rollback(args))
    elif command == "FILTER":
        spec = parse_filters(args)
        if spec is None:
            print("ERR ARG")
        else:
            lines = render_rows(filtered(engine.registry.all_tasks(), spec))
            for line in lines:
                print(line)
    elif command == "LEADERBOARD":
        if len(args) != 1:
            print("ERR SYNTAX")
        else:
            limit = parse_int(args[0])
            if limit is None or not 0 <= limit <= 100:
                print("ERR ARG")
            else:
                lines = render_leaderboard(
                    leaderboard(engine.registry.all_tasks(), limit))
                for line in lines:
                    print(line)
    elif command == "REPORT":
        if args:
            print("ERR SYNTAX")
        else:
            print(render_report(compute(engine.registry.all_tasks())))
    else:
        print("ERR COMMAND")
    return False


def run(stream):
    """Read protocol lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    while True:
        line = stream.readline()
        if not line:
            break
        tokens = tokenize(line)
        if not tokens:
            continue
        if handle(tokens, engine):
            break


if __name__ == "__main__":
    run(sys.stdin)
