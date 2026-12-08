"""Command router and stdin -> stdout protocol loop."""

import sys

from lexer import check_keys, int_arg, parse_line, valid_id
from journal import JournalLog
from metrics import build_stats, render_rank, render_stats
from ops import OperationEngine, err, ok, render_eval, score_party
from registry import Repository
from search import leaderboard, resolve_members

MAX_TOP_K = 128
MAX_ROLLBACK = 32
MUTATORS = ("REGISTER", "UPDATE", "REMOVE", "FORM")


def handle_eval(repo, args):
    """EVAL with a pid scores one party; a bare EVAL reports aggregate stats."""
    allowed, extra = check_keys(args, ("pid",))
    if not allowed:
        return [err("SYNTAX", "key=%s" % extra)["line"]]
    if "pid" not in args:
        return [render_stats(build_stats(repo))]
    pid = args["pid"]
    if not valid_id(pid):
        return [err("BAD_ARG", "pid")["line"]]
    party = repo.find_party(pid)
    if party is None:
        return [err("NOT_FOUND", "pid=%s" % pid)["line"]]
    members = resolve_members(repo, party)
    if not members:
        return [err("EMPTY", "pid=%s" % pid)["line"]]
    return [render_eval(score_party(repo, party, members))]


def handle_leaderboard(repo, args):
    """LEADERBOARD k=<n> emits a header plus ranked rows."""
    allowed, extra = check_keys(args, ("k",))
    if not allowed:
        return [err("SYNTAX", "key=%s" % extra)["line"]]
    good, limit = int_arg(args, "k")
    if not good or limit < 1 or limit > MAX_TOP_K:
        return [err("BAD_ARG", "k")["line"]]
    rows = leaderboard(repo, limit)
    if not rows:
        return [err("EMPTY", "parties")["line"]]
    lines = ["OK LEADERBOARD k=%d shown=%d" % (limit, len(rows))]
    for index, entry in enumerate(rows, start=1):
        lines.append(render_rank(index, entry))
    return lines


def handle_rollback(repo, journal, args):
    """ROLLBACK n=<n> replays snapshots backwards."""
    allowed, extra = check_keys(args, ("n",))
    if not allowed:
        return [err("SYNTAX", "key=%s" % extra)["line"]]
    good, steps = int_arg(args, "n")
    if not good or steps < 1 or steps > MAX_ROLLBACK:
        return [err("BAD_ARG", "n")["line"]]
    if journal.depth() == 0:
        return [err("EMPTY", "journal")["line"]]
    applied = journal.rollback(repo, steps)
    return [ok("OK ROLLBACK n=%d seq=%d" % (applied, journal.depth()))["line"]]


def dispatch(repo, journal, engine, cmd, args):
    """Route one parsed command, returning output lines and a stop flag."""
    if cmd in ("EXIT", "QUIT"):
        if args:
            return [err("SYNTAX", "exit_takes_no_args")["line"]], False
        return [], True
    if cmd == "REGISTER":
        return [engine.register(args)["line"]], False
    if cmd == "UPDATE":
        return [engine.update(args)["line"]], False
    if cmd == "REMOVE":
        return [engine.remove(args)["line"]], False
    if cmd == "FORM":
        return [engine.form(args)["line"]], False
    if cmd == "EVAL":
        return handle_eval(repo, args), False
    if cmd == "LEADERBOARD":
        return handle_leaderboard(repo, args), False
    if cmd == "ROLLBACK":
        return handle_rollback(repo, journal, args), False
    return [err("UNKNOWN", "cmd=%s" % cmd)["line"]], False


def run(stream, sink):
    """Read lines until EOF/EXIT, writing every produced line to sink."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    for raw in stream:
        text = raw.strip()
        if text == "":
            continue
        cmd, args, problem = parse_line(text)
        if problem is not None:
            sink.write(problem + "\n")
            continue
        if cmd == "":
            continue
        lines, stop = dispatch(repo, journal, engine, cmd, args)
        for line in lines:
            sink.write(line + "\n")
        if stop:
            return 0
    return 0


def main(argv):
    """Entry point: ignore argv, run the protocol on stdin."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(0 if main(sys.argv) == 0 else 1)
