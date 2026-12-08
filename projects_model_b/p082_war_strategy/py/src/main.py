"""Command router and deterministic stdin-to-stdout game loop."""

import sys

from lexer import ProtocolError, BAD_ARG, allow_only, parse_line
from ops import OperationEngine
import search
import metrics


def handle_report(engine, args):
    """Route REPORT modes while rejecting cross-mode arguments."""
    base = {"mode", "owner", "terrain", "min_income", "max_income",
            "min_troops", "max_troops", "sort", "dir", "limit", "k"}
    allow_only(args, base)
    if "mode" not in args:
        raise ProtocolError(BAD_ARG, "missing mode")
    mode = args["mode"]
    if mode == "filter":
        rows = search.filter_territories(engine.registry.all_items(), args)
        return metrics.render_filter(rows)
    if mode == "leaderboard":
        allow_only(args, {"mode", "k"})
        rows = search.leaderboard(engine.registry.owner_totals(), args)
        return metrics.render_leaderboard(rows)
    if mode == "stats":
        allow_only(args, {"mode"})
        items = engine.registry.all_items()
        return [metrics.render_stats(items, len(engine.registry.owner_totals()))]
    raise ProtocolError(BAD_ARG, "mode " + mode)


def dispatch(engine, command, args):
    """Execute one non-exit command and return zero or more output lines."""
    if command == "INIT":
        return [engine.init(args)]
    if command == "REGISTER":
        return [engine.register(args)]
    if command == "MOBILIZE":
        return [engine.mobilize(args)]
    if command == "MARCH":
        return [engine.march(args)]
    if command == "ROLLBACK":
        return [engine.rollback(args)]
    if command == "INSPECT":
        return [metrics.render_inspect(engine.inspect(args))]
    if command == "REPORT":
        return handle_report(engine, args)
    raise ProtocolError("UNKNOWN_CMD", command)


def run(stream):
    """Read commands until EOF or EXIT/QUIT, always recovering from errors."""
    engine = OperationEngine()
    while True:
        line = stream.readline()
        if not line:
            break
        try:
            parsed = parse_line(line)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                break
            for output in dispatch(engine, command, args):
                print(output)
        except ProtocolError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")


def main():
    """CLI entry point."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
