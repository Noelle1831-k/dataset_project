"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize
from store import Store
from mutations import cmd_add, cmd_del, cmd_user, cmd_avail, cmd_log
from history import undo_last, has_undo
from ranking import cmd_plan, cmd_rank
from analytics import cmd_stats

ROUTES = {
    "ADD": cmd_add,
    "DEL": cmd_del,
    "USER": cmd_user,
    "AVAIL": cmd_avail,
    "PLAN": cmd_plan,
    "LOG": cmd_log,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
}


def cmd_undo(store, toks):
    """UNDO"""
    if len(toks) != 1:
        return ["ERR BAD_ARGS"]
    if not has_undo(store):
        return ["ERR NO_UNDO"]
    kind = undo_last(store)
    if kind is None:
        return ["ERR NO_UNDO"]
    return ["OK UNDO " + kind]


def dispatch(store, toks):
    """Route one token list to its handler; unknown verbs stay recoverable."""
    verb = toks[0]
    if verb == "UNDO":
        return cmd_undo(store, toks)
    handler = ROUTES.get(verb)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    return handler(store, toks)


def run_stream(handle):
    """Consume every line and write responses in order."""
    store = Store()
    for raw in handle:
        line = raw.strip()
        if len(line) == 0:
            continue
        toks = tokenize(line)
        if len(toks) == 0:
            continue
        verb = toks[0]
        if verb == "QUIT":
            break
        for out in dispatch(store, toks):
            sys.stdout.write(out + "\n")
    return 0


def main():
    """Entry point mirroring the shared CLI contract."""
    status = run_stream(sys.stdin)
    sys.stdout.flush()
    sys.exit(status)


if __name__ == "__main__":
    main()
