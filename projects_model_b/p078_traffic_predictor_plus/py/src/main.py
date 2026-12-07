"""Branching command router and stdin-to-stdout traffic CLI."""

import sys

import journal
import lexer
import ops
import registry
import search
from lexer import ProtocolError


def dispatch(engine, command, pairs):
    """Map a protocol verb to its operation and return response lines."""
    if command == "REGISTER":
        return engine.register(pairs)
    if command == "UPDATE":
        return engine.update(pairs)
    if command == "REMOVE":
        return engine.remove(pairs)
    if command == "ROLLBACK":
        return engine.rollback(pairs)
    if command == "PREDICT":
        return search.forecast(engine.repository, pairs)
    if command == "ROUTE":
        return search.route(engine.repository, pairs)
    if command == "REPORT":
        return search.report(engine.repository, pairs)
    raise ProtocolError("UNKNOWN")


def run(stream):
    """Consume protocol lines until EOF or an explicit exit command."""
    repository = registry.Repository()
    log = journal.JournalLog()
    engine = ops.OperationEngine(repository, log)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, tokens = lexer.tokenize(line)
            if command in ("EXIT", "QUIT"):
                if tokens:
                    raise ProtocolError("SYNTAX")
                return 0
            pairs = lexer.parse_pairs(tokens)
            for response in dispatch(engine, command, pairs):
                print(response)
        except ProtocolError as error:
            print("ERR " + error.code)
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
