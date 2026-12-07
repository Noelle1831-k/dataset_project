"""Create/update inventory transitions and stockout accounting."""

from history import push
from parser import (
    ERR_ARGS,
    ERR_CAPACITY,
    ERR_CASH,
    ERR_RANGE,
    ERR_SKU,
    ERR_STATE,
    arity,
    int_arg,
    valid_sku,
)
from store import accrue_holding, ensure_sku, total_onhand

MAX_HISTORY = 64


def trim_history(state):
    while len(state.history) > MAX_HISTORY:
        state.history.pop(0)


def cmd_buy(state, tokens):
    if not arity(tokens, 4):
        return ERR_ARGS
    qty = int_arg(tokens, 2)
    cost = int_arg(tokens, 3)
    if qty is None or cost is None:
        return ERR_ARGS
    if qty < 1 or cost < 0:
        return ERR_RANGE
    if not valid_sku(tokens[1]):
        return ERR_SKU
    if not state.ready:
        return ERR_STATE
    spend = qty * cost
    if spend > state.cash:
        return ERR_CASH
    if total_onhand(state) + qty > state.capacity:
        return ERR_CAPACITY
    sku = ensure_sku(state, tokens[1])
    push(state)
    pooled = sku.on_hand * sku.avg_cost + spend
    sku.avg_cost = pooled // (sku.on_hand + qty)
    sku.on_hand += qty
    state.cash -= spend
    state.tick += 1
    accrue_holding(state)
    trim_history(state)
    return "OK BUY %s %d %d" % (sku.name, sku.on_hand, state.cash)


def cmd_sell(state, tokens):
    if not arity(tokens, 4):
        return ERR_ARGS
    qty = int_arg(tokens, 2)
    price = int_arg(tokens, 3)
    if qty is None or price is None:
        return ERR_ARGS
    if qty < 1 or price < 0:
        return ERR_RANGE
    if not valid_sku(tokens[1]):
        return ERR_SKU
    if not state.ready:
        return ERR_STATE
    sku = ensure_sku(state, tokens[1])
    push(state)
    fulfilled = qty if qty < sku.on_hand else sku.on_hand
    missed = qty - fulfilled
    sku.on_hand -= fulfilled
    sku.sold += fulfilled
    sku.revenue += fulfilled * price
    sku.demand += qty
    sku.stockouts += missed
    earned = fulfilled * price
    state.cash += earned
    state.cogs += fulfilled * sku.avg_cost
    state.tick += 1
    accrue_holding(state)
    trim_history(state)
    return "OK SELL %s %d %d %d" % (sku.name, fulfilled, missed, state.cash)
