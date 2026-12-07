"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import cmd_stats
from history import cmd_undo
from mutations import cmd_buy, cmd_sell
from parser import ERR_ARGS, ERR_CMD, ERR_RANGE, int_arg, tokenize
from query import cmd_query
from ranking import cmd_rank
from store import State


def do_init(state, tokens):
    if len(tokens) != 3:
        return ERR_ARGS
    cash = int_arg(tokens, 1)
    capacity = int_arg(tokens, 2)
    if cash is None or capacity is None:
        return ERR_ARGS
    if cash < 0 or capacity < 0:
        return ERR_RANGE
    state.ready = True
    state.cash = cash
    state.capacity = capacity
    state.tick = 0
    state.holding = 0
    state.cogs = 0
    state.skus = {}
    state.history = []
    return "OK INIT %d %d" % (cash, capacity)


HANDLERS = {
    "INIT": do_init,
    "BUY": cmd_buy,
    "SELL": cmd_sell,
    "QUERY": cmd_query,
    "RANK": cmd_rank,
    "STATS": cmd_stats,
    "UNDO": cmd_undo,
}


def dispatch(state, tokens):
    handler = HANDLERS.get(tokens[0])
    if handler is None:
        return ERR_CMD
    return handler(state, tokens)


def run(stream):
    state = State()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        print(dispatch(state, tokens))


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
