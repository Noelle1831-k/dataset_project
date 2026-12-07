"""Command router and stdin -> stdout loop for the lyrics analyzer."""

import sys

import journal
import lexer
import ops
import registry
import search


def dispatch(engine, store, command, rest):
    """Route one command to its handler and return output lines."""
    if command == "REGISTER":
        return engine.register(rest)
    if command == "LINE":
        return engine.add_line(rest)
    if command == "UPDATE":
        return engine.update(rest)
    if command == "REMOVE":
        return engine.remove(rest)
    if command == "REPORT":
        return engine.report(rest)
    if command == "ROLLBACK":
        return engine.rollback(rest)
    if command == "LEADERBOARD":
        try:
            pairs = lexer.split_pairs(rest)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        return search.leaderboard(store, pairs)
    return ["ERR UNKNOWN_COMMAND"]


def run(stream):
    """Consume newline-delimited commands until EXIT, QUIT or EOF."""
    store = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(store, log)
    for raw in stream:
        command, rest = lexer.split_command(raw)
        if command is None:
            continue
        if command in ("EXIT", "QUIT"):
            break
        try:
            lines = dispatch(engine, store, command, rest)
        except ValueError as exc:
            lines = ["ERR " + str(exc)]
        except (KeyError, ArithmeticError):
            lines = ["ERR BAD_ARG"]
        for line in lines:
            print(line)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
