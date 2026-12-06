"""stdin -> stdout command dispatcher for the EventPlanner engine."""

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


def dispatch(toks, state, hist):
    command = toks[0].upper()
    if command == "EVENT":
        return mutations.cmd_event(state, hist, toks)
    if command == "VENDOR":
        return mutations.cmd_vendor(state, hist, toks)
    if command == "UPDATE":
        return mutations.cmd_update(state, hist, toks)
    if command == "REMOVE":
        return mutations.cmd_remove(state, hist, toks)
    if command == "UNDO":
        return history.cmd_undo(state, hist)
    if command == "PLAN":
        return ranking.cmd_plan(state, toks)
    if command == "RECOMMEND":
        return ranking.cmd_recommend(state, toks)
    if command == "QUERY":
        return query.cmd_query(state, toks)
    if command == "STATS":
        return analytics.cmd_stats(state, toks)
    return ["ERR UNKNOWN"]


def main():
    state = store.new_store()
    hist = history.History()
    out = []
    for raw in sys.stdin:
        toks = parser.tokenize(raw)
        if not toks:
            continue
        if toks[0].upper() == "QUIT":
            break
        out.extend(dispatch(toks, state, hist))
    for line in out:
        sys.stdout.write(line + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
