"""stdin -> stdout command dispatcher for the restaurant engine."""

import sys

import analytics
import history
import mutations
import parser
import ranking
import store

HANDLERS = {
    "BUY": mutations.buy,
    "DISH": mutations.add_dish,
    "STAFF": mutations.add_staff,
    "SERVE": mutations.serve,
    "DROP": mutations.drop_dish,
}


def apply(state, hist, handler, args):
    history.record(state, hist)
    result = handler(state, args)
    if result.startswith("ERR"):
        history.drop(hist)
    return result


def init(state, hist, args):
    if len(args) != 2:
        return state, "ERR SYNTAX"
    cash = parser.parse_int(args[0])
    stock = parser.parse_int(args[1])
    if cash is None or stock is None:
        return state, "ERR SYNTAX"
    if cash < 0 or cash > 1000000000 or stock < 0 or stock > 1000000:
        return state, "ERR ARG"
    hist.clear()
    return store.new_state(cash, stock), "OK INIT %d %d" % (cash, stock)


def dispatch(state, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "INIT":
        return init(state, hist, args)
    if state is None:
        return state, "ERR NO_INIT"
    if cmd == "UNDO":
        if len(args) == 0:
            return state, history.undo_steps(state, hist, 1)
        if len(args) != 1:
            return state, "ERR SYNTAX"
        steps = parser.parse_int(args[0])
        if steps is None:
            return state, "ERR SYNTAX"
        if steps < 1 or steps > store.MAX_HISTORY:
            return state, "ERR ARG"
        return state, history.undo_steps(state, hist, steps)
    if cmd == "STEP":
        history.record(state, hist)
        result = mutations.close_tick(state)
        if result.startswith("ERR"):
            history.drop(hist)
        return state, result
    if cmd == "RANK":
        if len(args) != 1:
            return state, "ERR SYNTAX"
        k = parser.parse_int(args[0])
        if k is None:
            return state, "ERR SYNTAX"
        if k < 1 or k > store.MAX_DISHES:
            return state, "ERR ARG"
        return state, ranking.rank_dishes(state, k)
    if cmd == "STATS":
        if len(args) != 0:
            return state, "ERR SYNTAX"
        return state, analytics.build_stats(state, history.depth(hist))
    handler = HANDLERS.get(cmd)
    if handler is None:
        return state, "ERR SYNTAX"
    return state, apply(state, hist, handler, args)


def run():
    state = None
    hist = []
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        state, result = dispatch(state, hist, tokens)
        print(result)


if __name__ == "__main__":
    run()
