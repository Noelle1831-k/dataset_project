"""Create / customize / schedule / cancel state transitions with invariant checks."""

from parser import CommandError
from store import Dish, Restaurant, Order, MAX_CUSTOMS, MAX_LINES, MODES, CUSTOM_TABLE


def add_restaurant(store, history, rid, name, capacity, prep):
    if rid in store.restaurants:
        raise CommandError("DUP")
    store.restaurants[rid] = Restaurant(rid, name, capacity, prep)
    history.push("RESTAURANT", rid, None)
    return rid


def add_dish(store, history, did, rid, name, price, prep, diet):
    if did in store.dishes:
        raise CommandError("DUP")
    if rid not in store.restaurants:
        raise CommandError("NOTFOUND")
    store.dishes[did] = Dish(did, rid, name, price, prep, diet)
    history.push("DISH", did, None)
    return did


def _resolve_lines(store, rid, pairs):
    """Validate every `dish:qty` pair against the restaurant menu."""
    if len(pairs) < 1:
        raise CommandError("SYNTAX")
    if len(pairs) > MAX_LINES:
        raise CommandError("LIMIT")
    seen = {}
    lines = []
    for dish_id, qty in pairs:
        if dish_id in seen:
            raise CommandError("DUP")
        seen[dish_id] = True
        dish = store.dishes.get(dish_id)
        if dish is None:
            raise CommandError("NOTFOUND")
        if dish.rid != rid:
            raise CommandError("ARG")
        lines.append((dish_id, qty))
    return lines


def _assert_capacity(store, rid, slot, skip_oid):
    if slot == -1:
        return
    capacity = store.restaurants[rid].capacity
    load = store.slot_load(rid, slot, skip_oid)
    if load >= capacity:
        raise CommandError("CAPACITY")


def add_order(store, history, oid, rid, slot, mode, pairs):
    if oid in store.orders:
        raise CommandError("DUP")
    restaurant = store.restaurants.get(rid)
    if restaurant is None:
        raise CommandError("NOTFOUND")
    if mode not in MODES:
        raise CommandError("ARG")
    lines = _resolve_lines(store, rid, pairs)
    _assert_capacity(store, rid, slot, oid)
    order = Order(oid, rid, slot, mode, lines)
    if slot == -1:
        order.status = "NEW"
    else:
        order.status = "SCHEDULED"
    store.orders[oid] = order
    history.push("ORDER", oid, None)
    return oid


def apply_custom(store, history, oid, code):
    order = store.orders.get(oid)
    if order is None:
        raise CommandError("NOTFOUND")
    if order.status == "CANCELED":
        raise CommandError("STATE")
    if code not in CUSTOM_TABLE:
        raise CommandError("ARG")
    if code in order.customs:
        raise CommandError("DUP")
    if len(order.customs) >= MAX_CUSTOMS:
        raise CommandError("LIMIT")
    history.push("CUSTOM", oid, order.copy())
    order.customs.append(code)
    if order.status == "NEW":
        order.status = "CUSTOMIZED"
    return oid


def schedule(store, history, oid, slot):
    order = store.orders.get(oid)
    if order is None:
        raise CommandError("NOTFOUND")
    if order.status == "CANCELED":
        raise CommandError("STATE")
    _assert_capacity(store, order.rid, slot, oid)
    history.push("SCHEDULE", oid, order.copy())
    order.slot = slot
    if slot == -1:
        if order.status == "SCHEDULED":
            order.status = "NEW"
    else:
        order.status = "SCHEDULED"
    return oid


def cancel(store, history, oid):
    order = store.orders.get(oid)
    if order is None:
        raise CommandError("NOTFOUND")
    if order.status == "CANCELED":
        raise CommandError("STATE")
    history.push("DEL", oid, order.copy())
    order.status = "CANCELED"
    return oid
