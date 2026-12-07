"""Undo stack: snapshot capture and inverse state replay."""

from parser import ERR_ARGS, ERR_STATE, ERR_UNDO, arity
from store import Sku

MAX_SNAPSHOT = 64


def capture(state):
    rows = {}
    for name, sku in state.skus.items():
        rows[name] = (
            sku.on_hand,
            sku.avg_cost,
            sku.sold,
            sku.revenue,
            sku.stockouts,
            sku.demand,
        )
    return {
        "cash": state.cash,
        "capacity": state.capacity,
        "tick": state.tick,
        "holding": state.holding,
        "cogs": state.cogs,
        "rows": rows,
    }


def push(state):
    state.history.append(capture(state))
    while len(state.history) > MAX_SNAPSHOT:
        state.history.pop(0)


def apply(state, snap):
    state.cash = snap["cash"]
    state.capacity = snap["capacity"]
    state.tick = snap["tick"] + 1
    state.holding = snap["holding"]
    state.cogs = snap["cogs"]
    state.skus = {}
    for name, row in snap["rows"].items():
        sku = Sku(name)
        sku.on_hand = row[0]
        sku.avg_cost = row[1]
        sku.sold = row[2]
        sku.revenue = row[3]
        sku.stockouts = row[4]
        sku.demand = row[5]
        state.skus[name] = sku


def cmd_undo(state, tokens):
    if not arity(tokens, 1):
        return ERR_ARGS
    if not state.ready:
        return ERR_STATE
    if not state.history:
        return ERR_UNDO
    apply(state, state.history.pop())
    return "OK UNDO %d %d" % (state.tick, state.cash)


def empty(state):
    state.history = []
