"""Line-protocol dispatcher and stdin execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def apply_mutation(state, hist, handler, args):
    snapshot = state.snapshot()
    ok, text = handler(state, args)
    if not ok:
        return False, [text]
    hist.record(snapshot)
    return True, [text]


def dispatch(state, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "CREATE":
        return apply_mutation(state, hist, mutations.create_ticket, args)
    if cmd == "UPDATE":
        return apply_mutation(state, hist, mutations.update_ticket, args)
    if cmd == "ASSIGN":
        return apply_mutation(state, hist, mutations.assign_ticket, args)
    if cmd == "ESCALATE":
        return apply_mutation(state, hist, mutations.escalate_ticket, args)
    if cmd == "PURGE":
        return apply_mutation(state, hist, mutations.purge_tickets, args)
    if cmd == "UNDO":
        if args:
            return False, ["ERR SYNTAX"]
        snapshot = hist.undo()
        if snapshot is None:
            return False, ["ERR UNDO_EMPTY"]
        state.restore(snapshot)
        return True, ["OK UNDO %d" % len(snapshot)]
    if cmd == "QUERY":
        return query.run_query(state, args)
    if cmd == "TOP":
        return ranking.run_top(state, args)
    if cmd == "STATS":
        if args:
            return False, ["ERR SYNTAX"]
        return True, analytics.build_stats(state)
    return False, ["ERR SYNTAX"]


def main():
    state = store.Store(store.MAX_TICKETS)
    hist = history.History(history.MAX_HISTORY)
    data = sys.stdin.read()
    for raw in data.splitlines():
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        ok, lines = dispatch(state, hist, tokens)
        if not ok and not lines:
            lines = ["ERR SYNTAX"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
