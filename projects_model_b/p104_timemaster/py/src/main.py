"""Command router and stdin/stdout protocol loop."""
import sys

from journal import JournalLog
from lexer import decode_int, reject_unknown, require_keys, tokenize
from metrics import build_report, render_report
from ops import OperationEngine
from registry import Registry
from search import (leaderboard_rows, pack_slots, render_leaderboard,
                    render_plan, select_for_plan)

EXIT_WORDS = ("EXIT", "QUIT")


def do_plan(registry, args):
    if reject_unknown(args, ("day", "limit")):
        return ["ERR ARG_SYNTAX"]
    if require_keys(args, ("day",)) is not None:
        return ["ERR ARG_MISSING"]
    day = decode_int(args["day"])
    if day is None:
        return ["ERR ARG_TYPE"]
    if day < 0 or day > 6:
        return ["ERR RANGE"]
    limit = 3
    if "limit" in args:
        limit = decode_int(args["limit"])
        if limit is None:
            return ["ERR ARG_TYPE"]
        if limit < 1 or limit > 10:
            return ["ERR RANGE"]
    slots, total, finish, score = pack_slots(select_for_plan(registry, day, limit))
    return render_plan(day, slots, total, finish, score)


def do_report(registry, args):
    if reject_unknown(args, ("day",)):
        return ["ERR ARG_SYNTAX"]
    scope = None
    if "day" in args and args["day"] != "all":
        scope = decode_int(args["day"])
        if scope is None:
            return ["ERR ARG_TYPE"]
        if scope < 0 or scope > 6:
            return ["ERR RANGE"]
    if scope is None:
        tasks = registry.all_tasks()
        label = "all"
        day_count = len(registry.days())
    else:
        tasks = registry.day_tasks(scope)
        label = "d%d" % scope
        day_count = 1
    return [render_report(build_report(tasks, label, day_count))]


def do_leaderboard(registry, args):
    if reject_unknown(args, ("k", "day")):
        return ["ERR ARG_SYNTAX"]
    limit = 3
    day_filter = None
    if "k" in args:
        limit = decode_int(args["k"])
        if limit is None:
            return ["ERR ARG_TYPE"]
        if limit < 1 or limit > 10:
            return ["ERR RANGE"]
    if "day" in args and args["day"] != "all":
        day_filter = decode_int(args["day"])
        if day_filter is None:
            return ["ERR ARG_TYPE"]
        if day_filter < 0 or day_filter > 6:
            return ["ERR RANGE"]
    return render_leaderboard(leaderboard_rows(registry, limit, day_filter))


def do_rollback(journal, registry, args):
    if reject_unknown(args, ("n",)):
        return ["ERR ARG_SYNTAX"]
    if require_keys(args, ("n",)) is not None:
        return ["ERR ARG_MISSING"]
    count = decode_int(args["n"])
    if count is None:
        return ["ERR ARG_TYPE"]
    if count < 1 or count > 50:
        return ["ERR RANGE"]
    applied = journal.rollback(registry, count)
    return ["OK ROLLBACK requested=%d applied=%d size=%d"
            % (count, applied, journal.size())]


def run(stream):
    """Consume protocol lines until EOF or an explicit exit verb."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        parsed = tokenize(raw)
        if parsed.error is not None:
            print("ERR " + parsed.error)
            continue
        if not parsed.cmd:
            continue
        if parsed.cmd in EXIT_WORDS:
            break
        if parsed.cmd == "REGISTER":
            lines = engine.register(parsed.args)
        elif parsed.cmd == "UPDATE":
            lines = engine.update(parsed.args)
        elif parsed.cmd == "REMOVE":
            lines = engine.remove(parsed.args)
        elif parsed.cmd == "PLAN":
            lines = do_plan(registry, parsed.args)
        elif parsed.cmd == "REPORT":
            lines = do_report(registry, parsed.args)
        elif parsed.cmd == "LEADERBOARD":
            lines = do_leaderboard(registry, parsed.args)
        elif parsed.cmd == "ROLLBACK":
            lines = do_rollback(journal, registry, parsed.args)
        else:
            lines = ["ERR UNKNOWN_CMD"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
