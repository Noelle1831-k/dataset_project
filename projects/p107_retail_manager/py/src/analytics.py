"""Daily economic simulation plus aggregate statistics reporting."""

try:
    from . import parser
    from . import store
except ImportError:
    import parser
    import store


def demand_for(state, sku, reputation):
    base = 12 + reputation // 4
    if sku["price"] <= sku["cost"]:
        demand = base * 3 // 2
    else:
        bp = (sku["price"] - sku["cost"]) * 10000 // sku["cost"]
        if bp <= 5000:
            demand = base * 3 // 2
        elif bp <= 10000:
            demand = base
        elif bp <= 20000:
            demand = base * 3 // 4
        else:
            demand = base // 2
    count = len(state.staff)
    if count == 0:
        demand = demand // 2
    else:
        bonus = count * 3
        if bonus > 15:
            bonus = 15
        demand += bonus
    if demand < 1:
        demand = 1
    return demand


def advance(state, days):
    if not state.ready:
        return "STATE"
    if state.cash < 0:
        return "BANKRUPT"
    if not parser.in_range(days, 1, parser.MAX_DAYS):
        return "ARG"
    for _ in range(days):
        bill = store.total_wages(state)
        state.wages += bill
        state.cash -= bill
        start_rep = state.reputation
        fills = 0
        shorts = 0
        for sku in state.skus.values():
            if sku["price"] <= 0 or sku["qty"] <= 0:
                continue
            want = demand_for(state, sku, start_rep)
            sold = want
            if sold > sku["qty"]:
                sold = sku["qty"]
            if sold < want:
                state.lost += want - sold
                state.stockouts += 1
                sku["stockouts"] += 1
                shorts += 1
            else:
                fills += 1
            if sold > 0:
                revenue = sold * sku["price"]
                sku["revenue"] += revenue
                state.revenue += revenue
                sku["cogs"] += sold * sku["cost"]
                state.cogs += sold * sku["cost"]
                sku["sold"] += sold
                sku["qty"] -= sold
                state.units_sold += sold
                state.cash += revenue
        state.reputation = start_rep + fills - 2 * shorts
        if state.reputation > 100:
            state.reputation = 100
        if state.reputation < 0:
            state.reputation = 0
        state.day += 1
        if state.cash < 0:
            break
    return None


def stats(state):
    active = 0
    profits = []
    for sku in state.skus.values():
        if sku["price"] > 0:
            active += 1
        if sku["sold"] > 0:
            profits.append(sku["revenue"] - sku["cogs"])
    gross = state.revenue - state.cogs
    net = gross - state.wages
    avg = 0
    median = 0
    if len(profits) > 0:
        total = sum(profits)
        avg = total // len(profits)
        profits.sort()
        median = profits[(len(profits) - 1) // 2]
    return (
        "STATS skus=%d active=%d sold=%d revenue=%d cogs=%d wages=%d gross=%d net=%d lost=%d avg=%d median=%d"
        % (
            len(state.skus),
            active,
            state.units_sold,
            state.revenue,
            state.cogs,
            state.wages,
            gross,
            net,
            state.lost,
            avg,
            median,
        )
    )
