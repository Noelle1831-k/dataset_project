"""Command router and stdin-to-stdout protocol loop."""
import sys

from domain import KINDS
from lexer import LexError, decode_line, parse_int, parse_text
from ops import OperationEngine


def enforce_keys(args, allowed):
    """Reject misspelled or unsupported keyword arguments."""
    if set(args) - set(allowed):
        raise LexError("SYNTAX")


def dispatch(engine, command, args):
    """Validate arguments, invoke the engine and return output lines."""
    if command == "INIT":
        enforce_keys(args, ("width", "shields"))
        width = parse_int(args, "width", 5, 20)
        shields = parse_int(args, "shields", 0, 10)
        return engine.initialize(width, shields), False
    if command == "SPAWN":
        enforce_keys(args, ("kind", "x", "hp"))
        kind = parse_text(args, "kind", KINDS)
        x = parse_int(args, "x", 0, 999)
        hp = parse_int(args, "hp", 1, 5)
        if engine.state.initialized and x >= engine.state.width:
            raise LexError("RANGE")
        return engine.spawn(kind, x, hp), False
    if command == "MOVE":
        enforce_keys(args, ("delta",))
        return engine.move(parse_int(args, "delta", -3, 3)), False
    if command == "FIRE":
        enforce_keys(args, ("id",))
        return engine.fire(parse_int(args, "id", 1, 9999)), False
    if command == "STEP":
        enforce_keys(args, ("n",))
        return engine.step(parse_int(args, "n", 1, 20)), False
    if command == "ROLLBACK":
        enforce_keys(args, ("steps",))
        return engine.rollback(parse_int(args, "steps", 1, 20)), False
    if command == "REPORT":
        enforce_keys(args, ("view", "kind", "n"))
        view = "state"
        kind = None
        limit = 5
        if "view" in args:
            view = parse_text(args, "view",
                              ("STATE", "ROSTER", "STATS", "TOP")).lower()
        if "kind" in args:
            kind = parse_text(args, "kind", KINDS)
        if "n" in args:
            limit = parse_int(args, "n", 1, 20)
        return engine.report(view, kind, limit), False
    raise LexError("CMD")


def run():
    """Read protocol lines until EOF, EXIT or QUIT."""
    engine = OperationEngine()
    while True:
        raw = sys.stdin.readline()
        if raw == "":
            return 0
        if not raw.strip():
            continue
        try:
            command, args = decode_line(raw)
            if command in ("EXIT", "QUIT"):
                return 0
            lines, stop = dispatch(engine, command, args)
            for line in lines:
                print(line)
            if stop:
                return 0
        except LexError as error:
            print("ERR %s" % error.code)
        except (ValueError, TypeError):
            print("ERR ARG")


if __name__ == "__main__":
    raise SystemExit(run())
