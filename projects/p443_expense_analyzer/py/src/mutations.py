"""State transitions with inverse-action generation."""

from store import make_expense, get_item, put_item, drop_item, set_budget, get_budget


def add_expense(store, eid, category, amount, day, history):
    """Insert a new expense; duplicate ids are rejected."""
    if get_item(store, eid) is not None:
        return "ERR DUP_ID"
    item = make_expense(eid, category, amount, day)
    put_item(store, item)
    history_record(history, "del", {"id": eid})
    return "OK ADD %d" % eid


def update_expense(store, eid, amount, day, history):
    """Change amount/day for an existing expense, preserving category."""
    old = get_item(store, eid)
    if old is None:
        return "ERR NO_ID"
    updated = dict(old)
    updated["amount"] = amount
    updated["day"] = day
    put_item(store, updated)
    inv = {"id": eid, "amount": old["amount"], "day": old["day"]}
    history_record(history, "restore", inv)
    return "OK UPDATE %d" % eid


def del_expense(store, eid, history):
    """Remove one expense, recording a full inverse snapshot."""
    old = drop_item(store, eid)
    if old is None:
        return "ERR NO_ID"
    inv = dict(old)
    history_record(history, "recreate", inv)
    return "OK DEL %d" % eid


def set_category_budget(store, category, cents, history):
    """Overwrite a category budget, recording the previous figure."""
    prev = set_budget(store, category, cents)
    history_record(history, "rebudget", {"category": category, "cents": prev})
    return "OK BUDGET %s %d" % (category, cents)


def restore_action(store, action):
    """Apply the inverse of one recorded action."""
    kind = action["kind"]
    payload = action["payload"]
    if kind == "del":
        drop_item(store, payload["id"])
    elif kind == "recreate":
        put_item(store, make_expense(payload["id"], payload["category"],
                                     payload["amount"], payload["day"]))
    elif kind == "restore":
        current = get_item(store, payload["id"])
        if current is not None:
            current["amount"] = payload["amount"]
            current["day"] = payload["day"]
    elif kind == "rebudget":
        set_budget(store, payload["category"], payload["cents"])
    return True


def history_record(history, kind, payload):
    """Push one inverse action onto the undo stack."""
    history.append({"kind": kind, "payload": payload})
