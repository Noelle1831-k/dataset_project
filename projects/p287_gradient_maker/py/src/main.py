"""stdin -> stdout command router; blank lines ignored, QUIT/EOF leaves cleanly."""

import sys

import analytics
import history
import mutations
import parser
import ranking
import store as store_mod


def dispatch(store, hist, toks):
    cmd = toks[0]
    args = toks[1:]
    if cmd == "DEF":
        return mutations.handle_def(store, hist, args)
    if cmd == "STOP":
        return mutations.handle_stop(store, hist, args)
    if cmd == "SET":
        return mutations.handle_set(store, hist, args)
    if cmd == "DEL":
        return mutations.handle_del(store, hist, args)
    if cmd == "UNDO":
        return history.handle_undo(store, hist, args)
    if cmd == "SAMPLE":
        return analytics.handle_sample(store, args)
    if cmd == "TOP":
        return ranking.handle_top(store, args)
    if cmd == "STATS":
        if len(args) > 0:
            return ["ERR ARG"]
        return analytics.stats_lines(store)
    return ["ERR CMD"]


def run():
    store = store_mod.Store()
    hist = history.History()
    for raw in sys.stdin:
        toks = parser.tokens(raw.strip())
        if not toks:
            continue
        if toks[0] == "QUIT":
            break
        for line in dispatch(store, hist, toks):
            print(line)


if __name__ == "__main__":
    run()
