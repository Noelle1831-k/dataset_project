"""stdin -> stdout command router for the Business Tycoon engine."""

import sys

import mutations
from analytics import state_line, stats_line
from history import History, undo
from parser import Err, arg_int, in_range, need, tokens
from query import query
from ranking import rank
from store import State


def init_company(state, history, toks):
    """INIT resets the whole empire and clears every rollback point."""
    need(toks, 3)
    cash = in_range(mutations.arg_int(toks, 1), 0, 1000000000000)
    capacity = in_range(mutations.arg_int(toks, 2), 0, 100000)
    state.reset(cash, capacity)
    history.clear()
    return ["OK INIT %d %d" % (cash, capacity)]


HANDLERS = {
    "HIRE": mutations.hire,
    "FIRE": mutations.fire,
    "RAISE": mutations.payraise,
    "BUY": mutations.buy,
    "PRICE": mutations.price,
    "SELL": mutations.sell,
    "MARKET": mutations.market,
    "STEP": mutations.step,
    "TOP": rank,
    "QUERY": query,
    "STATE": state_line,
    "STATS": stats_line,
}


def dispatch(state, history, toks):
    """Route one tokenized line, returning the lines to print."""
    name = toks[0].upper()
    if name == "INIT":
        return init_company(state, history, toks)
    if name == "QUIT":
        need(toks, 1)
        return None
    if name == "UNDO":
        if not state.initialized:
            raise Err("STATE")
        return undo(state, history, toks)
    handler = HANDLERS.get(name)
    if handler is None:
        raise Err("UNKNOWN")
    if not state.initialized:
        raise Err("STATE")
    if name in ("HIRE", "FIRE", "RAISE", "BUY", "PRICE", "SELL", "MARKET", "STEP"):
        history.push(state)
        try:
            return handler(state, toks)
        except Err:
            history.pop()
            raise
    return handler(state, toks)


def main():
    """Read commands until EOF or QUIT; every rejection stays on stdout."""
    state = State()
    history = History()
    for raw in sys.stdin:
        toks = tokens(raw)
        if len(toks) == 0:
            continue
        try:
            lines = dispatch(state, history, toks)
        except Err as err:
            lines = ["ERR " + err.code]
        except Exception:
            lines = ["ERR INTERNAL"]
        if lines is None:
            break
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
