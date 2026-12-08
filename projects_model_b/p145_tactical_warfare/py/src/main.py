"""Tactical Warfare stdin/stdout command router."""

import sys

from journal import JournalLog
from lexer import parse_line
from metrics import dispatch_report
from ops import OperationEngine
from registry import Registry


def run(argv=None):
    del argv
    registry = Registry()
    journal = JournalLog()
    operations = OperationEngine(registry, journal)
    while True:
        raw = sys.stdin.readline()
        if not raw:
            break
        parsed, error = parse_line(raw)
        if error:
            print(f"ERR {error}")
            continue
        if parsed is None:
            continue
        if parsed.command == "EXIT":
            if parsed.args:
                print("ERR SYNTAX")
                continue
            print("BYE")
            break
        if parsed.command == "REPORT":
            if not registry.initialized:
                print("ERR STATE")
                continue
            lines, error = dispatch_report(registry, parsed)
        else:
            lines, error = operations.handle(parsed)
        if error:
            print(f"ERR {error}")
            continue
        if lines:
            if isinstance(lines, str):
                lines = [lines]
            for line in lines:
                print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(run(sys.argv))
