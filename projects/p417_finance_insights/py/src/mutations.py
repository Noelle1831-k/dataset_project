def make_transaction(ident, typ, amount, category, date):
    return {
        "id": ident,
        "type": typ,
        "amount": amount,
        "category": category,
        "date": date,
    }


def add_transaction(store, history, ident, typ, amount, category, date):
    item = make_transaction(ident, typ, amount, category, date)
    if not store.insert(item):
        return "DUP_ID"
    history.record_add(ident)
    return "OK"


def update_transaction(store, history, ident, typ, amount, category, date):
    before = store.find(ident)
    if before is None:
        return "NOT_FOUND"
    item = make_transaction(ident, typ, amount, category, date)
    if not store.replace(item):
        return "NOT_FOUND"
    history.record("UPDATE", before)
    return "OK"


def delete_transaction(store, history, ident):
    before = store.remove(ident)
    if before is None:
        return "NOT_FOUND"
    history.record("DEL", before)
    return "OK"


def apply_undo(store, history):
    action = history.undo()
    if action is None:
        return None
    kind = action["kind"]
    before = action["before"]
    if kind == "ADD":
        store.remove(action["id"])
    elif kind == "UPDATE":
        store.restore(before)
    elif kind == "DEL":
        store.restore(before)
    return (kind, action["id"])


def transaction_count(store):
    total = 0
    for _ in store.items.values():
        total += 1
    return total
