"""Command router and stdin-to-stdout loop for the War Command engine."""
import sys
from domain import World
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from lexer import parse_line, require_keys
from search import select_units, render_front
from metrics import MetricsCalculator


def route(parsed, world, registry, journal, engine):
    """Dispatch one parsed command and return output lines plus stop flag."""
    command = parsed.command
    if command == "INIT":
        return engine.init(parsed), False
    if command == "DEPLOY":
        return engine.deploy(parsed), False
    if command == "ORDER":
        return engine.order(parsed), False
    if command == "ROLLBACK":
        return journal.rollback(parsed, world, registry), False
    if command == "FRONT":
        if not world.initialized:
            return (False, ["ERR NO_INIT"]), False
        units, err = select_units(registry, parsed)
        if err:
            return (False, [f"ERR {err}"]), False
        return (True, render_front(units)), False
    if command == "REPORT":
        if not world.initialized:
            return (False, ["ERR NO_INIT"]), False
        if require_keys(parsed, ()):
            return (False, ["ERR SYNTAX"]), False
        return (True, [MetricsCalculator(world, registry).render()]), False
    if command in ("EXIT", "QUIT"):
        return (True, ["BYE"]), True
    return (False, ["ERR SYNTAX"]), False


def main():
    """Run the line-oriented campaign simulator until EOF or an exit verb."""
    world = World()
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(world, registry, journal)
    for raw in sys.stdin:
        parsed = parse_line(raw)
        if parsed is None:
            continue
        if parsed.error:
            print(f"ERR {parsed.error}")
            continue
        try:
            (ok, lines), stop = route(parsed, world, registry, journal, engine)
        except Exception:
            print("ERR SYNTAX")
            continue
        if not ok and lines and not lines[0].startswith("ERR"):
            lines = ["ERR SYNTAX"]
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
