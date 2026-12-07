"""Deterministic multi-key ranking of dishes by revenue and volume."""

from parser import CommandError
from store import order_subtotal


def _insert_sorted(rows, row):
    """Insert one row into a descending ranking prefix (stable by comparator)."""
    pos = len(rows)
    for i in range(len(rows)):
        if _beats(row, rows[i]):
            pos = i
            break
    rows.insert(pos, row)
    return rows


def _beats(left, right):
    """Total order: revenue desc, units desc, then dish id asc."""
    if left[2] != right[2]:
        return left[2] > right[2]
    if left[1] != right[1]:
        return left[1] > right[1]
    return left[0] < right[0]


def build_rank_table(store, rid):
    """Aggregate per-dish revenue across live orders, then rank them."""
    units, _money = store.dish_revenue(rid)
    net = {}
    for key in sorted(units):
        net[key] = 0
    for order in store.sorted_orders():
        if order.rid != rid or order.status == "CANCELED":
            continue
        share = _line_share(store, order)
        for dish_id, value in share:
            net[dish_id] += value
    rows = []
    for dish_id in sorted(units):
        row = (dish_id, units[dish_id], net[dish_id])
        _insert_sorted(rows, row)
    return rows


def _line_share(store, order):
    """Attribute the order's net subtotal back to its lines, floor-split."""
    total = order_subtotal(store, order)
    gross = 0
    for dish_id, qty in order.lines:
        gross += store.dishes[dish_id].price * qty
    pairs = []
    if gross <= 0:
        return pairs
    for dish_id, qty in order.lines:
        part = (total * store.dishes[dish_id].price * qty) // gross
        pairs.append((dish_id, part))
    return pairs


def rank_report(store, rid, k):
    if rid not in store.restaurants:
        raise CommandError("NOTFOUND")
    if k < 1:
        raise CommandError("ARG")
    rows = build_rank_table(store, rid)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    lines = ["OK RANK %d %d" % (rid, limit)]
    for pos in range(limit):
        dish_id, units, money = rows[pos]
        dish = store.dishes[dish_id]
        lines.append("RANK %d %d %s %d %d" % (pos + 1, dish_id, dish.name, units, money))
    return lines
