"""Command router and the stdin -> stdout execution loop."""

import sys

from analytics import find_lines, stats_lines
from history import History
from mutations import apply_add, apply_book, apply_delete, apply_update
from parser import in_range, is_blank, is_comment, parse_int, split_tokens
from query import build_candidates
from ranking import take_top
from store import Store

FIND_MIN = 1
FIND_MAX = 10


def run_find(store, toks):
    if len(toks) != 3:
        return "ERR BAD_ARG"
    target = store.find(toks[1])
    if target is None:
        return "ERR NO_ID"
    limit = parse_int(toks[2])
    if not in_range(limit, FIND_MIN, FIND_MAX):
        return "ERR BAD_ARG"
    rows = take_top(build_candidates(store, target), limit)
    if not rows:
        return "OK NONE"
    return find_lines(rows)


def dispatch(store, history, toks):
    """Return the reply text, or None when the session must stop."""
    verb = toks[0].upper()
    if verb == "ADD":
        return apply_add(store, history, toks)
    if verb == "UPDATE":
        return apply_update(store, history, toks)
    if verb == "DEL":
        return apply_delete(store, history, toks)
    if verb == "BOOK":
        return apply_book(store, history, toks)
    if verb == "FIND":
        return run_find(store, toks)
    if verb == "UNDO":
        if len(toks) != 1:
            return "ERR BAD_ARG"
        return history.undo(store)
    if verb == "STATS":
        if len(toks) != 1:
            return "ERR BAD_ARG"
        return "\n".join(stats_lines(store))
    if verb == "QUIT":
        return None
    return "ERR UNKNOWN_CMD"


def main():
    store = Store()
    history = History()
    replies = []
    for raw in sys.stdin:
        line = raw.rstrip("\n")
        if is_blank(line) or is_comment(line):
            continue
        toks = split_tokens(line)
        if not toks:
            continue
        reply = dispatch(store, history, toks)
        if reply is None:
            break
        replies.append(reply)
    if replies:
        print("\n".join(replies))


if __name__ == "__main__":
    main()
