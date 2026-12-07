"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def dispatch(store, hist, tok):
    """Route one tokenized command to its handler."""
    head = tok[0].upper()
    if head == "INIT":
        return mutations.do_init(store, hist, tok)
    if head == "ADD":
        return mutations.do_add(store, hist, tok)
    if head == "HINT":
        return mutations.do_hint(store, hist, tok)
    if head == "SOLVE":
        return mutations.do_solve(store, hist, tok)
    if head == "MOVE":
        return mutations.do_move(store, hist, tok)
    if head == "QUERY":
        return query.do_query(store, tok)
    if head == "RANK":
        return ranking.do_rank(store, tok)
    if head == "UNDO":
        if not store.ready:
            return ["ERR INIT"]
        if not parser.arity(tok, 1):
            return ["ERR ARG"]
        return history.undo(store, hist)
    if head == "STATS":
        if not store.ready:
            return ["ERR INIT"]
        return analytics.do_stats(store)
    if head == "STATE":
        if not store.ready:
            return ["ERR INIT"]
        return analytics.do_state(store, hist)
    return ["ERR CMD"]


def run(stream):
    """Drain the input stream and print every handler response."""
    store = Store()
    hist = history.History()
    for raw in stream:
        line = raw.strip()
        if line == "" or line.startswith("#"):
            continue
        tok = parser.tokens(line)
        if len(tok) == 0:
            continue
        if tok[0].upper() == "QUIT":
            break
        for out in dispatch(store, hist, tok):
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
