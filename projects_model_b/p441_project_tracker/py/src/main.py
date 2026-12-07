"""Command router and stdin -> stdout protocol loop."""

import sys

from journal import JournalLog
from lexer import parse_int, parse_word, require_keys, tokenize
from metrics import build_report
from ops import apply_register, apply_remove, apply_update
from registry import Registry
from search import apply_filter


def emit(lines):
    """Write zero or more response lines with trailing newlines."""
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
        sys.stdout.flush()


def inspect(registry, args):
    """Return the single-project projection or an error code."""
    err = require_keys(args, ("id",))
    if err:
        return err, []
    pid = parse_word(args["id"], 32)
    if pid is None:
        return "BAD_ID", []
    project = registry.get(pid)
    if project is None:
        return "NOT_FOUND", []
    return None, [project.to_line()]


def rollback(registry, journal, args):
    """Replay the requested number of journal snapshots."""
    err = require_keys(args, ("n",))
    if err:
        return err, []
    count = parse_int(args["n"], 0, 1000000)
    if count is None:
        return "BAD_N", []
    state = journal.rollback(count)
    if state is None:
        return "ROLLBACK_RANGE", []
    registry.restore(state)
    return None, ["OK ROLLBACK n=%d count=%d" % (count, registry.size())]


def dispatch(registry, journal, verb, args):
    """Table-driven verb routing; returns (stop, lines)."""
    if verb in ("EXIT", "QUIT"):
        return True, []
    if verb == "REGISTER":
        err, lines = apply_register(registry, journal, args)
    elif verb == "UPDATE":
        err, lines = apply_update(registry, journal, args)
    elif verb == "REMOVE":
        err, lines = apply_remove(registry, journal, args)
    elif verb == "ROLLBACK":
        err, lines = rollback(registry, journal, args)
    elif verb == "FILTER":
        err, lines = apply_filter(registry, args)
    elif verb == "REPORT":
        err, lines = None, build_report(registry)
    elif verb == "INSPECT":
        err, lines = inspect(registry, args)
    else:
        err, lines = "UNKNOWN_CMD", []
    if err is not None:
        return False, ["ERR %s" % err]
    return False, lines


def run():
    """Read protocol lines until EOF or an explicit exit verb."""
    registry = Registry()
    journal = JournalLog()
    while True:
        raw = sys.stdin.readline()
        if raw == "":
            break
        verb, args, err = tokenize(raw)
        if verb is None:
            continue
        if err is not None:
            emit(["ERR %s" % err])
            continue
        stop, lines = dispatch(registry, journal, verb, args)
        emit(lines)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
