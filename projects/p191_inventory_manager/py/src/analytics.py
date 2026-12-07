"""Aggregate inventory statistics and efficiency scoring."""

from parser import ERR_ARGS, ERR_STATE, arity
from store import total_onhand


def median_cost(state):
    values = sorted(sku.avg_cost for sku in state.skus.values() if sku.on_hand > 0)
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def totals(state):
    agg = {"revenue": 0, "sold": 0, "demand": 0, "stockouts": 0}
    for sku in state.skus.values():
        agg["revenue"] += sku.revenue
        agg["sold"] += sku.sold
        agg["demand"] += sku.demand
        agg["stockouts"] += sku.stockouts
    return agg


def ratios(state):
    agg = totals(state)
    onhand = total_onhand(state)
    stock_bps = agg["stockouts"] * 10000 // max(1, agg["demand"])
    turn_bps = agg["sold"] * 10000 // max(1, onhand)
    return stock_bps, turn_bps, onhand


def cmd_stats(state, tokens):
    if not arity(tokens, 1):
        return ERR_ARGS
    if not state.ready:
        return ERR_STATE
    agg = totals(state)
    stock_bps, turn_bps, onhand = ratios(state)
    base = max(1, state.cogs)
    revenue_yield = agg["revenue"] * 10000 // base
    holding_drag = state.holding * 10000 // base
    score = revenue_yield - holding_drag
    return (
        "STATS skus=%d onhand=%d cash=%d revenue=%d cogs=%d holding=%d sold=%d "
        "stockout_bps=%d turnover_bps=%d median_cost=%d score=%d"
        % (
            len(state.skus),
            onhand,
            state.cash,
            agg["revenue"],
            state.cogs,
            state.holding,
            agg["sold"],
            stock_bps,
            turn_bps,
            median_cost(state),
            score,
        )
    )
