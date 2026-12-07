"""Command router and stdin-to-stdout process loop."""

import sys

from journal import JournalLog
from lexer import ProtocolError, tokenize
from metrics import render_report
from ops import OperationEngine
from registry import Registry
from search import run_search


def dispatch(engine, registry, command, args):
    """Map one command to output lines, preserving the engine state."""
    if command == "REGISTER":
        return [engine.register(args)]
    if command == "UPDATE":
        return [engine.update(args)]
    if command == "REMOVE":
        return [engine.remove(args)]
    if command == "MENTOR":
        return [engine.mentor(args)]
    if command == "ROLLBACK":
        return [engine.rollback(args)]
    if command == "SEARCH":
        return run_search(registry, args)
    if command == "REPORT":
        if args:
            raise ProtocolError("SYNTAX")
        return render_report(registry)
    return ["ERR UNKNOWN"]


def run(stdin):
    """Read line commands until EOF or a bare EXIT/QUIT token."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stdin:
        try:
            parsed = tokenize(raw)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                if args:
                    print("ERR SYNTAX")
                    continue
                return 0
            for line in dispatch(engine, registry, command, args):
                print(line)
        except ProtocolError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
