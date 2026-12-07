"""Integer-safe aggregates and the multi-line STATS report."""

import query
import store


def median(sorted_prices):
    n = len(sorted_prices)
    if n == 0:
        return 0
    if n % 2 == 1:
        return sorted_prices[n // 2]
    lo = sorted_prices[n // 2 - 1]
    hi = sorted_prices[n // 2]
    return (lo + hi) // 2


def mean(prices):
    if len(prices) == 0:
        return 0
    return sum(prices) // len(prices)


def build_stats(state, undo_depth):
    prices = query.price_list(state)
    net = state["revenue"] - state["cost"]
    best = query.best_by_net(state)
    if best is None:
        top_name = "-"
        top_net = 0
    else:
        top_name = best[0]
        top_net = best[1]
    lines = [
        "CASH %d" % state["cash"],
        "TICK %d" % state["tick"],
        "STOCK %d" % state["stock"],
        "DISHES %d" % query.menu_size(state),
        "STAFF %d" % len(state["staff"]),
        "ACTIVE %d" % query.count_active_staff(state),
        "REVENUE %d" % state["revenue"],
        "PROFIT %d" % net,
        "PLATES %d" % state["plates"],
        "UNITCOST %d" % store.UNIT_COST,
        "UNDO %d" % undo_depth,
        "AVGPRICE %d" % mean(prices),
        "MEDIAN %d" % median(prices),
        "TOP %s %d" % (top_name, top_net),
    ]
    return "\n".join(lines)
