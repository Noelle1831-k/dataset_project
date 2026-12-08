"""Command router and deterministic stdin-to-stdout game loop."""

import sys
from journal import Journal
from lexer import BLANK, parse_line, require_keys
from metrics import render_state, render_stats
from ops import OperationEngine
from registry import Registry
from search import render_enemies, render_top


def route(command, fields, reg, engine):
    """Dispatch one parsed command to operations or a report renderer."""
    if command == "INIT":
        return engine.init(fields)
    if command == "SPAWN":
        return engine.spawn(fields)
    if command == "FIRE":
        return engine.fire(fields)
    if command == "MOVE":
        return engine.move(fields)
    if command == "UPGRADE":
        return engine.upgrade(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "REPORT":
        if "mode" not in fields:
            return ["ERR ARG"]
        mode = fields["mode"].lower()
        if mode == "state":
            return render_state(reg) if not require_keys(fields, ("mode",)) else ["ERR ARG"]
        if mode == "stats":
            return render_stats(reg) if not require_keys(fields, ("mode",)) else ["ERR ARG"]
        if mode == "enemies":
            return render_enemies(reg, fields)
        if mode == "top":
            return render_top(reg, fields)
        return ["ERR ARG"]
    return ["ERR COMMAND"]


def repl(stream):
    """Consume lines until EOF or an explicit exit and always return zero."""
    reg = Registry()
    journal = Journal()
    engine = OperationEngine(reg, journal)
    for raw in stream:
        command, error, fields = parse_line(raw)
        if command == BLANK:
            continue
        if error is not None:
            print(f"ERR {error}")
            continue
        if command in ("EXIT", "QUIT"):
            if fields:
                print("ERR ARG")
                continue
            break
        if command not in ("INIT", "SPAWN", "FIRE", "MOVE", "UPGRADE", "ROLLBACK", "REPORT"):
            print("ERR COMMAND")
            continue
        if not reg.initialized and command != "INIT":
            print("ERR STATE")
            continue
        for line in route(command, fields, reg, engine):
            print(line)
    return 0


def main():
    """Entry point for the Python reference implementation."""
    return repl(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
