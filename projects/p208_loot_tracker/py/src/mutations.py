"""Create / update / delete / expire state transitions and their guards."""

from parser import parse_fields, parse_int, is_token, in_range
from store import Item, MAX_QTY, MAX_VALUE, MAX_EXPIRES


def build_item(item_id, name, cat, qty, value, expires):
    """Construct a validated item record."""
    if not in_range(item_id, 1, 999999):
        return None
    if not is_token(name) or not is_token(cat):
        return None
    if not in_range(qty, 0, MAX_QTY):
        return None
    if not in_range(value, 0, MAX_VALUE):
        return None
    if not in_range(expires, 0, MAX_EXPIRES):
        return None
    return Item(item_id, name, cat, qty, value, expires)


def add_item(store, tokens):
    """ADD id name cat qty value expires -> OK ADD <id> <total>"""
    if len(tokens) != 6:
        return ("ARG", [], None)
    item_id = parse_int(tokens[0])
    if item_id is None:
        return ("ARG", [], None)
    nums = parse_fields(tokens[3:], 3)
    if nums is None:
        return ("ARG", [], None)
    qty, value, expires = nums
    item = build_item(item_id, tokens[1], tokens[2], qty, value, expires)
    if item is None:
        return ("ARG", [], None)
    if store.has(item_id):
        return ("DUP_ID", [], None)
    if store.at_capacity():
        return ("ARG", [], None)
    store.put(item)
    entry = {"kind": "ADD", "id": item_id}
    return (None, ["OK ADD %d %d" % (item_id, item.total())], entry)


def update_item(store, tokens):
    """UPDATE id qty value expires -> OK UPDATE <id> <total>"""
    nums = parse_fields(tokens, 4)
    if nums is None:
        return ("ARG", [], None)
    item_id, qty, value, expires = nums
    current = store.get(item_id)
    if current is None:
        return ("NO_ID", [], None)
    if not in_range(qty, 0, MAX_QTY):
        return ("ARG", [], None)
    if not in_range(value, 0, MAX_VALUE):
        return ("ARG", [], None)
    if not in_range(expires, 0, MAX_EXPIRES):
        return ("ARG", [], None)
    previous = current.copy()
    current.qty = qty
    current.value = value
    current.expires = expires
    store.revision += 1
    entry = {"kind": "UPDATE", "before": previous}
    return (None, ["OK UPDATE %d %d" % (item_id, current.total())], entry)


def remove_item(store, tokens):
    """REMOVE id -> OK REMOVE <id>"""
    if len(tokens) != 1:
        return ("ARG", [], None)
    item_id = parse_int(tokens[0])
    if item_id is None:
        return ("ARG", [], None)
    current = store.get(item_id)
    if current is None:
        return ("NO_ID", [], None)
    snapshot = current.copy()
    store.drop(item_id)
    entry = {"kind": "REMOVE", "item": snapshot}
    return (None, ["OK REMOVE %d" % item_id], entry)


def tick(store, tokens):
    """TICK n decrements every expiry and reports the newly expired stacks."""
    if len(tokens) != 1:
        return ("ARG", [], None)
    steps = parse_int(tokens[0])
    if steps is None or not in_range(steps, 1, 10000):
        return ("ARG", [], None)
    touched = []
    expired_ids = []
    for item_id in store.ids():
        item = store.get(item_id)
        before = item.expires
        touched.append((item_id, before))
        if before == 0:
            continue
        item.expires = 0 if before <= steps else before - steps
        if item.expires == 0:
            expired_ids.append(item_id)
    store.revision += 1
    out = ["OK TICK %d %d" % (steps, len(expired_ids))]
    for item_id in expired_ids:
        out.append("EXPIRE %d" % item_id)
    warnings = []
    for item_id in store.ids():
        item = store.get(item_id)
        if 0 < item.expires <= 3:
            warnings.append((item.expires, item_id))
    warnings.sort()
    for pair in warnings:
        out.append("WARN %d %d" % (pair[1], pair[0]))
    entry = {"kind": "TICK", "touched": touched}
    return (None, out, entry)
