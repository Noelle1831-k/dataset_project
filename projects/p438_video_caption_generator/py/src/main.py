"""stdin -> stdout dispatcher and execution loop for the caption engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod


def dispatch(store, recorder, cmd, args):
    """Route one tokenised command to the owning module."""
    if cmd in mutations.MUTATING:
        return mutations.apply(store, recorder, cmd, args)
    if cmd == "UNDO":
        return history.handle_undo(store, recorder)
    if cmd == "LIST":
        return query.handle_list(store, args)
    if cmd == "TOP":
        return ranking.handle_top(store, args)
    if cmd == "STATS":
        return analytics.handle_stats(store, args)
    return ["ERR SYNTAX"]


def run(stream):
    store = store_mod.new_store()
    recorder = history.History()
    for raw in stream:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        cmd = tokens[0].upper()
        if cmd == "QUIT":
            break
        for row in dispatch(store, recorder, cmd, tokens[1:]):
            print(row)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
