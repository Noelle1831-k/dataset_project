try:
    from .domain import plan_budget, plan_capacity
except ImportError:
    from domain import plan_budget, plan_capacity


def menu_stats(prices):
    """Return count, sum, floor average and integer median for prices."""
    ordered = sorted(prices)
    count = len(ordered)
    if count == 0:
        return (0, 0, 0, 0)
    total = 0
    for price in ordered:
        total += price
    average = total // count
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    return (count, total, average, median)


def render_register(user):
    return "OK REGISTERED %s plan=%s capacity=%d budget=%d zip=%d" % (
        user.uid,
        user.plan,
        plan_capacity(user.plan),
        plan_budget(user.plan),
        user.zipcode,
    )


def render_item(item):
    return "OK ITEM %s restaurant=%s price=%d prep=%d slots=%d" % (
        item.item_id,
        item.restaurant,
        item.price,
        item.prep,
        item.slots,
    )


def render_basket(verb, user, item_id, qty, meals, subtotal):
    return "OK %s %s item=%s qty=%d meals=%d/%d subtotal=%d/%d" % (
        verb,
        user.uid,
        item_id,
        qty,
        meals,
        plan_capacity(user.plan),
        subtotal,
        plan_budget(user.plan),
    )


def render_schedule(user, fee, subtotal):
    return "OK SCHEDULE %s day=%d window=%d fee=%d total=%d subtotal=%d" % (
        user.uid,
        user.day,
        user.window,
        fee,
        subtotal + fee,
        subtotal,
    )


def render_rollback(user, meals, subtotal):
    return "OK ROLLBACK %s version=%d meals=%d subtotal=%d day=%d window=%d" % (
        user.uid,
        user.version,
        meals,
        subtotal,
        user.day,
        user.window,
    )


def render_leaderboard(rows, stats):
    lines = []
    for rank, (restaurant, score) in enumerate(rows, start=1):
        lines.append("TOP %d|%s|qty=%d|revenue=%d" % (rank, restaurant, score[0], score[1]))
    total_qty = sum(score[0] for _, score in rows)
    total_revenue = sum(score[1] for _, score in rows)
    lines.append(
        "STATS items=%d qty=%d revenue=%d avg_price=%d median_price=%d"
        % (stats[0], total_qty, total_revenue, stats[2], stats[3])
    )
    return lines
