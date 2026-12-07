"""Integer statistical rollups and canonical record formatting."""


def _median(values):
    """Return the exact integer median, averaging the middle pair by floor."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _percentile(values, percent):
    """Nearest-rank integer percentile without floating-point arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    return ordered[max(0, rank - 1)]


def _leaderboard(registry, active, top):
    """Aggregate active revenue per restaurant, then rank deterministically."""
    rows = {}
    for order in active:
        dish = registry.dishes[order.did]
        revenue, count = rows.get(dish.rest, (0, 0))
        rows[dish.rest] = (revenue + dish.price * order.qty, count + 1)
    ranked = sorted(rows.items(), key=lambda item: (-item[1][0], -item[1][1], item[0]))
    lines = []
    for index, (rest, (revenue, count)) in enumerate(ranked[:top], 1):
        lines.append("RANK rank=" + str(index) + " rest=" + rest + " orders=" +
                     str(count) + " revenue=" + str(revenue))
    return lines


def build_report(registry, top):
    """Render global counters, order-ticket statistics, and restaurant ranks."""
    active = registry.active_orders()
    tickets = []
    revenue = 0
    for order in active:
        dish = registry.dishes[order.did]
        value = dish.price * order.qty + (299 if order.mode == "delivery" else 0)
        tickets.append(value)
        revenue += value
    mean = revenue // len(active) if active else 0
    outliers = 0
    if active:
        outliers = sum(1 for value in tickets if value > mean * 2)
    dishes, orders, active_count, cancelled = registry.counts()
    line = ("REPORT dishes=" + str(dishes) + " orders=" + str(orders) +
            " active=" + str(active_count) + " cancelled=" + str(cancelled) +
            " revenue=" + str(revenue) + " avg_ticket=" + str(mean) +
            " median_ticket=" + str(_median(tickets)) +
            " p90_ticket=" + str(_percentile(tickets, 90)) +
            " outliers=" + str(outliers))
    return [line] + _leaderboard(registry, active, top)


def render_dish(dish):
    """Format one menu row."""
    tags = ",".join(dish.tags) if dish.tags else "-"
    return ("DISH id=" + dish.did + " rest=" + dish.rest + " price=" + str(dish.price) +
            " prep=" + str(dish.prep) + " tags=" + tags)


def render_order(order, dish, total):
    """Format one order row."""
    return ("ORDER id=" + order.oid + " dish=" + order.did + " rest=" + dish.rest +
            " qty=" + str(order.qty) + " mode=" + order.mode + " slot=" + str(order.slot) +
            " total=" + str(total) + " status=" + order.status)
