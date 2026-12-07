"""Filtering, range scans and listing renderers for menus and order books."""

from parser import CommandError
from store import order_fee, order_prep, order_subtotal, order_total, order_units


def _order_sort_key(order):
    """Scheduled slots first (ascending), unscheduled last, then id."""
    if order.slot < 0:
        return (1, 0, order.id)
    return (0, order.slot, order.id)


def menu_report(store, rid):
    if rid not in store.restaurants:
        raise CommandError("NOTFOUND")
    dishes = store.sorted_dishes(rid)
    lines = ["OK MENU %d %d" % (rid, len(dishes))]
    for dish in dishes:
        lines.append("DISH %d %d %s %d %d %s" % (
            dish.id, dish.rid, dish.name, dish.price, dish.prep, dish.diet))
    return lines


def orders_report(store, rid, status):
    if rid not in store.restaurants:
        raise CommandError("NOTFOUND")
    matches = []
    for order in store.sorted_orders():
        if order.rid != rid:
            continue
        if status != "ALL" and order.status != status:
            continue
        matches.append(order)
    matches.sort(key=_order_sort_key)
    lines = ["OK ORDERS %d %d" % (rid, len(matches))]
    for order in matches:
        customs = "-"
        if len(order.customs) > 0:
            customs = ",".join(order.customs)
        lines.append("ORDER %d %d %s %s %d %d %d %d %d %s" % (
            order.id, order.slot, order.mode, order.status,
            order_units(order), order_subtotal(store, order),
            order_fee(store, order), order_total(store, order),
            order_prep(store, order), customs))
    return lines


def dish_lookup(store, rid, did):
    """Range-scan helper: find one dish constrained to a restaurant menu."""
    if did not in store.dishes:
        raise CommandError("NOTFOUND")
    dish = store.dishes[did]
    if dish.rid != rid:
        raise CommandError("NOTFOUND")
    return dish
