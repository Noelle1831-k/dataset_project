"""Stdin-to-stdout CLI router for the expedition simulator."""
import sys
from domain import Expedition
from journal import JournalLog
from metrics import render_report
from ops import OperationEngine
from registry import Registry


def build_engine():
    state = Expedition()
    registry = Registry(state)
    return OperationEngine(state, registry, JournalLog())


def execute(engine, line):
    """Route one protocol line; return (output lines, stop flag)."""
    tokens = line.strip().split()
    if not tokens:
        return [], False
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if not args and command in ("INIT", "DIVE", "COLLECT", "SURFACE", "ROLLBACK"):
        pass
    if command == "INIT":
        return engine.init(args), False
    if command == "DIVE":
        return engine.dive(args), False
    if command == "COLLECT":
        return engine.collect(args), False
    if command == "SURFACE":
        return engine.surface(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "REPORT":
        return render_report(engine, args), False
    return [f"ERR CMD {command}"], False


def main():
    engine = build_engine()
    for raw in sys.stdin:
        lines, stop = execute(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
