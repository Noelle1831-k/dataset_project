"""Command router and stdin->stdout loop for the conquest engine."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from lexer import LexError, parse_line
from metrics import render_report
from ops import Engine, err, ok
from search import handle_filter, handle_leaderboard


def handle_report(engine):
    if not engine.initialized:
        return err("NOT_INIT")
    return ok(render_report(engine.registry, engine.gold, engine.turn,
                            engine.faction))


def dispatch(engine, verb, args):
    """Route one decoded verb to its domain handler."""
    if verb == "INIT":
        return engine.init(args)
    if verb == "RECRUIT":
        return engine.recruit(args)
    if verb == "MARCH":
        return engine.march(args)
    if verb == "FORTIFY":
        return engine.fortify(args)
    if verb == "TICK":
        return engine.tick(args)
    if verb == "ROLLBACK":
        return engine.rollback(args)
    if verb == "INSPECT":
        return engine.inspect(args)
    if verb == "FILTER":
        args["registry"] = engine.registry
        return handle_filter(args)
    if verb == "LEADERBOARD":
        args["registry"] = engine.registry
        return handle_leaderboard(args)
    if verb == "REPORT":
        return handle_report(engine)
    return err("UNKNOWN_CMD")


def run(lines, out):
    """Execute a whole protocol stream, appending canonical output lines."""
    engine = Engine()
    for raw in lines:
        try:
            verb, args = parse_line(raw)
        except LexError as exc:
            if exc.code != "EMPTY":
                out.append("ERR " + exc.code)
            continue
        if verb in ("EXIT", "QUIT"):
            out.append("BYE")
            return
        try:
            result = dispatch(engine, verb, args)
        except LexError as exc:
            out.append("ERR " + exc.code)
            continue
        if result.ok:
            out.extend(result.lines)
        else:
            out.append("ERR " + result.code)


def main():
    out = []
    run(sys.stdin.read().splitlines(), out)
    sys.stdout.write("\n".join(out))
    if out:
        sys.stdout.write("\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
