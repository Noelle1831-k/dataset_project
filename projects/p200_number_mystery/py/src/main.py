"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import tokenize
from store import Store


def dispatch(store, toks):
    """Route one tokenised command to its handler, returning output lines."""
    cmd = toks[0].upper()
    if cmd == "LEVEL":
        return mutations.create_level(store, toks)
    if cmd == "SHOW":
        return query.show_level(store, toks)
    if cmd == "ANSWER":
        return mutations.answer_level(store, toks)
    if cmd == "HINT":
        return mutations.request_hint(store, toks)
    if cmd == "UNDO":
        return history.undo(store, toks)
    if cmd == "LIST":
        return query.list_levels(store, toks)
    if cmd == "TOP":
        return ranking.top_levels(store, toks)
    if cmd == "STATS":
        return analytics.stats(store, toks)
    return ["ERR UNKNOWN_CMD"]


def run(stream):
    """Consume input lines until QUIT or EOF; always return exit code zero."""
    store = Store()
    for raw in stream:
        toks = tokenize(raw)
        if len(toks) == 0:
            continue
        if toks[0].upper() == "QUIT":
            return 0
        for line in dispatch(store, toks):
            print(line)
    return 0


def main():
    code = run(sys.stdin)
    sys.stdout.flush()
    return code


if __name__ == "__main__":
    sys.exit(main())
