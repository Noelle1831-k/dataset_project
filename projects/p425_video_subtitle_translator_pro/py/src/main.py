"""stdin -> stdout command loop for the subtitle translator engine."""

import sys

import parser
import store
import mutations
import history
import query
import ranking
import analytics


def do_undo(state, args):
    if len(args) != 1:
        return ["ERR ARGC"]
    if not parser.valid_id(args[0]):
        return ["ERR BAD_ID"]
    if store.lookup(state["store"], args[0]) is None:
        return ["ERR NO_VIDEO"]
    outcome = history.undo(state, args[0])
    if outcome is None:
        return ["ERR NO_UNDO"]
    op, affected = outcome
    return ["OK UNDO %s %s %d" % (args[0], op, affected)]


def handle(state, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "SETUP":
        return mutations.do_setup(state, args)
    if cmd == "ADD":
        return mutations.do_add(state, args)
    if cmd == "TRANS":
        return mutations.do_trans(state, args)
    if cmd == "AUTO":
        return mutations.do_auto(state, args)
    if cmd == "EDIT":
        return mutations.do_edit(state, args)
    if cmd == "DEL":
        return mutations.do_del(state, args)
    if cmd == "UNDO":
        return do_undo(state, args)
    if cmd == "QUERY":
        return query.run(state, args)
    if cmd == "RANK":
        return ranking.run(state, args)
    if cmd == "STATS":
        return analytics.run_stats(state, args)
    if cmd == "EXPORT":
        return analytics.run_export(state, args)
    return ["ERR UNKNOWN"]


def main():
    state = {"store": {}, "history": []}
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in handle(state, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
