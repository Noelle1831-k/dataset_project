"""Core containers: expense records, category budgets, derived indexes."""


def make_expense(eid, category, amount, day):
    """Build one immutable-in-shape record."""
    return {"id": eid, "category": category, "amount": amount, "day": day}


def new_store():
    """Fresh ledger state with empty collections."""
    return {"items": {}, "budgets": {}, "next_seq": 0}


def store_clear(store):
    """Reset all collections in place."""
    store["items"] = {}
    store["budgets"] = {}
    store["next_seq"] = 0


def get_item(store, eid):
    """Lookup by id, returning None when absent."""
    if eid in store["items"]:
        return store["items"][eid]
    return None


def put_item(store, item):
    """Insert or replace one record."""
    store["items"][item["id"]] = item


def drop_item(store, eid):
    """Remove a record, returning the removed record or None."""
    if eid not in store["items"]:
        return None
    old = store["items"][eid]
    del store["items"][eid]
    return old


def item_count(store):
    """Number of live expenses."""
    return len(store["items"])


def set_budget(store, category, cents):
    """Assign a category budget; returns previous value."""
    prev = store["budgets"].get(category, 0)
    store["budgets"][category] = cents
    return prev


def get_budget(store, category):
    """Budget for a category, defaulting to zero."""
    return store["budgets"].get(category, 0)


def category_totals(store):
    """Aggregate spend per category as a dict of integer cents."""
    totals = {}
    for item in store["items"].values():
        cat = item["category"]
        totals[cat] = totals.get(cat, 0) + item["amount"]
    return totals


def known_categories(store):
    """All categories that either have spend or a budget."""
    names = set()
    for item in store["items"].values():
        names.add(item["category"])
    for name in store["budgets"].keys():
        names.add(name)
    return names


def max_day(store):
    """Highest day value present, 0 when the ledger is empty."""
    best = 0
    for item in store["items"].values():
        if item["day"] > best:
            best = item["day"]
    return best
