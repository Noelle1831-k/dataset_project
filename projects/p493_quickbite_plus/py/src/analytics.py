"""Aggregate reporting over live orders, restaurants, dishes and the journal."""


def top_restaurant(store, revenue):
    """Highest earning kitchen; ties resolved by lexicographically smaller id."""
    best = None
    best_revenue = -1
    for house in store.restaurants:
        total = 0
        for record in store.orders:
            if record.rid == house.rid:
                total += record.total
        if total <= 0:
            continue
        if total > best_revenue or (total == best_revenue and house.rid < best.rid):
            best = house
            best_revenue = total
    if best is None:
        return "-"
    return best.rid


def top_dish(store):
    """Most ordered dish by unit count; ties resolved by smaller id."""
    best = None
    best_qty = 0
    for dish in store.dishes:
        units = 0
        for record in store.orders:
            if record.did == dish.did:
                units += record.qty
        if units <= 0:
            continue
        if units > best_qty or (units == best_qty and dish.did < best.did):
            best = dish
            best_qty = units
    if best is None:
        return "-"
    return best.did


def stats_lines(store, journal):
    revenue = store.totals()
    active = len(store.orders)
    if active > 0:
        average = revenue // active
    else:
        average = 0
    line = "STATS orders=%d active=%d revenue=%d avg=%d top_restaurant=%s top_dish=%s actions=%d" % (
        store.orders_placed, active, revenue, average,
        top_restaurant(store, revenue), top_dish(store), journal.size())
    return ([line, "END 1"], 1)
