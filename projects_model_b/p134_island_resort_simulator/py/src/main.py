"""Table-driven stdin/stdout command router for the resort simulator."""
import sys
from lexer import tokenize, parse_int, parse_kind, require, only
from domain import capture
from journal import Journal
from ops import Operations
from metrics import format_stats
from search import select, render_top, valid_kind, valid_sort

INT_MAX = 1000000000


def report(app, journal, args):
    """Validate and render state, statistics, or leaderboard reports."""
    err = require(args, ("mode",))
    if err:
        return [], err
    mode = args["mode"]
    if mode in ("state", "stats"):
        err = only(args, ("mode",))
        if err:
            return [], err
        if mode == "state":
            state = app.state
            return ["STATE budget=%d target=%d reputation=%d ticks=%d facilities=%d "
                    "guests=%d revenue=%d version=%d status=%s"
                    % (state.budget, state.target, state.reputation, state.ticks,
                       app.registry.count(), state.guests, state.revenue,
                       journal.version(), state.status())], None
        return [format_stats(app.registry.all())], None
    if mode == "top":
        err = only(args, ("mode", "kind", "limit", "sort"))
        if err:
            return [], err
        kind = args.get("kind", "all")
        if not valid_kind(kind):
            return [], "KIND"
        sort_key = args.get("sort", "appeal")
        if not valid_sort(sort_key):
            return [], "ARG"
        limit, err = parse_int(args.get("limit", "3"), 0, 100)
        if err:
            return [], err
        return render_top(select(app.registry.all(), kind, sort_key, limit)), None
    return [], "ARG"


def handle(app, journal, cmd, args):
    """Route one parsed command; return output lines and a stop flag."""
    if cmd in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARG"], False
        return [], True
    if cmd == "INIT":
        lines, err = app.init(args)
        if err:
            return ["ERR " + err], False
        journal.reset(capture(app.state, app.registry))
        return lines, False
    if not app.ready:
        return ["ERR INIT"], False
    if cmd == "REPORT":
        lines, err = report(app, journal, args)
    elif cmd == "ROLLBACK":
        lines, err = app.rollback(journal, args)
    elif cmd == "BUILD":
        lines, err = app.build(args)
    elif cmd == "UPDATE":
        lines, err = app.update(args)
    elif cmd == "REMOVE":
        lines, err = app.remove(args)
    elif cmd == "TICK":
        lines, err = app.tick(args)
    else:
        return ["ERR UNKNOWN"], False
    if err:
        return ["ERR " + err], False
    if cmd in ("BUILD", "UPDATE", "REMOVE", "TICK"):
        journal.record(capture(app.state, app.registry))
    return lines, False


def run():
    """Consume the line protocol until EOF or an exit command."""
    app = Operations()
    journal = Journal()
    for raw in sys.stdin:
        cmd, args, err = tokenize(raw)
        if err:
            print("ERR " + err)
            continue
        if not cmd:
            continue
        lines, stop = handle(app, journal, cmd, args)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
