"""Aggregate statistics: totals, integer mean/median and peak slot detection."""

from parser import CommandError
from store import order_total, order_units


def _sort_values(values):
    """Ascending insertion sort for the median multiset."""
    ordered = []
    for value in values:
        pos = len(ordered)
        for i in range(len(ordered)):
            if value < ordered[i]:
                pos = i
                break
        ordered.insert(pos, value)
    return ordered


def median_of(values):
    if len(values) == 0:
        return 0
    ordered = _sort_values(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    low = ordered[mid - 1]
    high = ordered[mid]
    return (low + high) // 2


def peak_slot(orders):
    """Most loaded scheduled slot; ties resolve to the smaller slot."""
    counts = {}
    for order in orders:
        if order.status == "CANCELED":
            continue
        if order.slot < 0:
            continue
        if order.slot in counts:
            counts[order.slot] += 1
        else:
            counts[order.slot] = 1
    best_slot = -1
    best_count = 0
    for slot in sorted(counts):
        if counts[slot] > best_count:
            best_count = counts[slot]
            best_slot = slot
    return best_slot, best_count


def stats_report(store, rid):
    scope = "ALL"
    if rid is not None:
        if rid not in store.restaurants:
            raise CommandError("NOTFOUND")
        scope = str(rid)
    orders = []
    for order in store.sorted_orders():
        if rid is not None and order.rid != rid:
            continue
        orders.append(order)
    active = []
    revenue = 0
    units = 0
    for order in orders:
        if order.status == "CANCELED":
            continue
        active.append(order)
        revenue += order_total(store, order)
        units += order_units(order)
    mean = 0
    if len(active) > 0:
        mean = revenue // len(active)
    totals = []
    for order in active:
        totals.append(order_total(store, order))
    median = median_of(totals)
    slot, count = peak_slot(active)
    peak_text = "-"
    if slot >= 0:
        peak_text = str(slot)
    line = ("OK STATS %s orders=%d active=%d units=%d revenue=%d avg=%d median=%d "
            "peak=%s peakcount=%d" % (scope, len(orders), len(active), units,
                                      revenue, mean, median, peak_text, count))
    return [line]