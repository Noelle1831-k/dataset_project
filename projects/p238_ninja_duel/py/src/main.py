import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as st


def handle_init(store, hist, args):
    if len(args) != 1:
        return "ERR ARGS"
    count = parser.parse_int(args[0])
    if count is None:
        return "ERR ARGS"
    if count < 1 or count > st.MAX_DUELS:
        return "ERR RANGE"
    store.init_duels(count)
    hist.clear()
    return "OK INIT %d" % count


def dispatch(store, hist, cmd, args):
    if cmd == "INIT":
        return handle_init(store, hist, args)
    if cmd == "SPAWN":
        return mutations.spawn(store, hist, args)
    if cmd == "MOVE":
        return mutations.move(store, hist, args)
    if cmd == "STRIKE":
        return mutations.strike(store, hist, args)
    if cmd == "UNDO":
        if len(args) != 0:
            return "ERR ARGS"
        return history.handle_undo(store, hist)
    if cmd == "STATE":
        return query.handle_state(store, args)
    if cmd == "TOP":
        return ranking.handle_top(store, args)
    if cmd == "STATS":
        if len(args) != 0:
            return "ERR ARGS"
        return analytics.handle_stats(store, hist)
    if cmd == "RESET":
        if len(args) != 0:
            return "ERR ARGS"
        return mutations.reset(store, hist)
    return "ERR CMD"


def run(lines):
    store = st.Store()
    hist = history.History()
    out = []
    for raw in lines:
        toks = parser.tokenize(raw)
        if not toks:
            continue
        cmd = toks[0].upper()
        if cmd == "QUIT":
            break
        out.append(dispatch(store, hist, cmd, toks[1:]))
    return out


def main():
    data = sys.stdin.read()
    for line in run(data.splitlines()):
        print(line)


if __name__ == "__main__":
    main()
