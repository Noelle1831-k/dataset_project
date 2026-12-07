"""Phrasebook stdin/stdout command loop and dispatch table."""
import sys

from journal import JournalLog
from lexer import decode
from ops import OperationEngine
from registry import Registry


def dispatch(engine, command, fields, registry, journal):
    """Route one non-exit command to the operation engine."""
    return engine.execute(command, fields, registry, journal)


def main():
    """Read protocol lines until EOF or a clean EXIT/QUIT."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine()
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        command, fields, error = decode(line)
        if command is None:
            continue
        if error is not None:
            print("ERR " + error)
            continue
        if command in ("EXIT", "QUIT"):
            if fields:
                print("ERR ARG")
                continue
            break
        lines, stop = dispatch(engine, command, fields, registry, journal)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
