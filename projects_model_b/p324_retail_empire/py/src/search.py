"""Predicate filtering, inventory scans and leaderboard ordering."""
from domain import net_profit
from metrics import store_line, total_line


def inventory_lines(store):
    """Item detail lines for one store, sorted by SKU."""
    lines = []
    for name in sorted(store.items):
        item = store.items[name]
        lines.append(
            "ITEM %s SKU=%s QTY=%d COST=%d PRICE=%d"
            % (store.sid, name, item.qty, item.avg_cost, item.price)
        )
    return lines


def region_report(reg, region):
    """Filter active stores by region and render a matched aggregate."""
    lines = ["FILTER REGION=%s COUNT=%d" % (region, sum(
        1 for store in reg.stores.values() if store.region == region))]
    for store in reg.ordered():
        if store.region == region:
            lines.append(store_line(store))
    lines.append(total_line(reg))
    return lines


def rank_report(reg, limit):
    """Top-K stores by net profit, revenue, then id."""
    stores = list(reg.stores.values())
    stores.sort(key=lambda store: (-net_profit(store), -store.revenue, store.sid))
    picked = stores[:limit]
    lines = ["LEADERBOARD COUNT=%d" % len(picked)]
    for position, store in enumerate(picked, start=1):
        lines.append(
            "RANK %d ID=%s NET=%d REVENUE=%d"
            % (position, store.sid, net_profit(store), store.revenue)
        )
    return lines


def all_report(reg):
    """Render every store in id order plus aggregate totals."""
    lines = [store_line(store) for store in reg.ordered()]
    lines.append(total_line(reg))
    return lines
