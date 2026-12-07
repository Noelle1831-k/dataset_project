"""Create, update, and delete transitions with validation and undo recording."""

from parser import parse_money, valid_category, valid_id, valid_name
from store import Product


def add_product(store, history, args):
    if len(args) not in (4, 5):
        return "ERR ARGS"
    pid, name, revenue_text, cost_text = args[:4]
    category = args[4] if len(args) == 5 else "general"
    if not valid_id(pid) or not valid_name(name) or not valid_category(category):
        return "ERR ARGS"
    revenue = parse_money(revenue_text, 1)
    cost = parse_money(cost_text, 0)
    if revenue is None or cost is None:
        return "ERR ARGS"
    if store.get(pid) is not None:
        return "ERR DUP"
    product = Product(pid, name, revenue, cost, category)
    store.add(product)
    history.record("ADD", product.snapshot())
    return "OK ADD " + pid + " " + str(product.margin())


def update_product(store, history, args):
    if len(args) != 3:
        return "ERR ARGS"
    pid = args[0]
    if not valid_id(pid):
        return "ERR ARGS"
    revenue = parse_money(args[1], 1)
    cost = parse_money(args[2], 0)
    if revenue is None or cost is None:
        return "ERR ARGS"
    old = store.get(pid)
    if old is None:
        return "ERR NOTFOUND"
    history.record("UPDATE", old.snapshot())
    product = Product(pid, old.name, revenue, cost, old.category)
    store.replace(product.snapshot())
    return "OK UPDATE " + pid + " " + str(product.margin())


def delete_product(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    pid = args[0]
    if not valid_id(pid):
        return "ERR ARGS"
    removed = store.remove(pid)
    if removed is None:
        return "ERR NOTFOUND"
    history.record("DELETE", removed.snapshot())
    return "OK DELETE " + pid
