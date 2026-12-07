"""Command router and stdin -> stdout engine loop."""
import sys

from journal import Journal
from lexer import ERR_BAD_ARG, require_keys, scan_line, valid_id
from metrics import (render_filter, render_inspect, render_leaderboard,
                     render_report)
from ops import OperationEngine
from registry import Registry
from search import collect_filter, collect_leaderboard


class Session:
    """Holds the registry, undo journal, and mutation engine for one run."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()
        self.engine = OperationEngine(self.registry, self.journal)


def cmd_mutate(args, session, method):
    return method(args)


def cmd_filter(args, session):
    rows, err = collect_filter(session.registry, args)
    return [err] if err else render_filter(rows, session.registry)


def cmd_leaderboard(args, session):
    data, err = collect_leaderboard(session.registry, args)
    if err:
        return [err]
    ranked, limit = data
    return render_leaderboard(ranked, limit)


def cmd_report(args, session):
    err = require_keys(args, ())
    return [err] if err else render_report(session.registry)


def cmd_inspect(args, session):
    err = require_keys(args, ("id",))
    if err:
        return [err]
    fid = args["id"]
    if not valid_id(fid):
        return [ERR_BAD_ARG]
    folder = session.registry.lookup(fid)
    if folder is None:
        return ["ERR NOT_FOUND"]
    return render_inspect(folder, session.registry)


ROUTES = {
    "REGISTER": lambda args, s: cmd_mutate(args, s, s.engine.register),
    "UPDATE": lambda args, s: cmd_mutate(args, s, s.engine.update),
    "REMOVE": lambda args, s: cmd_mutate(args, s, s.engine.remove),
    "ROLLBACK": lambda args, s: cmd_mutate(args, s, s.engine.rollback),
    "FILTER": cmd_filter,
    "LEADERBOARD": cmd_leaderboard,
    "REPORT": cmd_report,
    "INSPECT": cmd_inspect,
}


def run(stream):
    """Execute the protocol until EXIT/QUIT/EOF; always returns 0."""
    session = Session()
    for raw in stream:
        scan = scan_line(raw)
        if not scan.command:
            continue
        if scan.command in ("EXIT", "QUIT"):
            break
        handler = ROUTES.get(scan.command)
        if handler is None:
            print("ERR UNKNOWN_CMD")
            continue
        if scan.error:
            print(scan.error)
            continue
        for line in handler(scan.args, session):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
