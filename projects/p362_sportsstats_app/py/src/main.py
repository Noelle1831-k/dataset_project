"""Command router and stdin -> stdout execution loop for SportsStats."""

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


def dispatch(state, hist, fields):
    """Route one tokenized command; None signals a clean QUIT."""
    cmd = fields[0]
    if cmd == "INIT":
        if len(fields) != 1:
            return ["ERR ARG"]
        state["players"] = {}
        hist.stack = []
        return ["OK INIT"]
    if cmd == "ADD":
        return mutations.do_add(state, hist, fields)
    if cmd == "RECORD":
        return mutations.do_record(state, hist, fields)
    if cmd == "DEL":
        return mutations.do_del(state, hist, fields)
    if cmd == "UNDO":
        if len(fields) != 1:
            return ["ERR ARG"]
        action = hist.undo(state)
        if action is None:
            return ["ERR NO_UNDO"]
        return ["OK UNDO %s" % action]
    if cmd == "SHOW":
        return query.do_show(state, fields)
    if cmd == "LIST":
        return query.do_list(state, fields)
    if cmd == "RANK":
        return ranking.do_rank(state, fields)
    if cmd == "STATS":
        return analytics.do_stats(state, fields)
    if cmd == "QUIT":
        return None
    return ["ERR CMD"]


def run():
    state = store.new_store()
    hist = history.History()
    for raw in sys.stdin:
        fields = parser.split_fields(raw)
        if len(fields) == 0:
            continue
        out = dispatch(state, hist, fields)
        if out is None:
            print("OK QUIT")
            return 0
        for line in out:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
