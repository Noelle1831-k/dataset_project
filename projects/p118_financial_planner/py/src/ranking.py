"""Deterministic expense-category ranking and budget alert classification."""


def spent_by_category(store):
    spends = {}
    for txn in store.txns:
        if txn["kind"] != "EX":
            continue
        spends[txn["cat"]] = spends.get(txn["cat"], 0) + txn["amount"]
    return spends


def top_categories(store, count):
    spends = spent_by_category(store)
    ordered = sorted(spends.items(), key=lambda pair: (-pair[1], pair[0]))
    return ordered[:count]


def basis_points(spent, limit):
    if limit <= 0:
        return -1
    return (spent * 10000) // limit


def budget_status(spent, limit):
    if limit <= 0:
        return "NONE"
    if spent > limit:
        return "OVER"
    if spent * 10000 >= limit * 9000:
        return "WATCH"
    return "OK"
