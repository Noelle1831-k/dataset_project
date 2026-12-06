def add_entry(store, history, kind, category, amount, note):
    """Append an entry after recording a pre-mutation snapshot."""
    history.push(store.snapshot())
    entry = store.insert(kind, category, amount, note)
    return "OK %d" % entry.eid


def update_amount(store, history, eid, amount):
    """Mutate one entry amount; reject unknown ids without history churn."""
    entry = store.find(eid)
    if entry is None:
        return "ERR NOTFOUND %d" % eid
    history.push(store.snapshot())
    entry.amount = amount
    return "OK %d" % entry.eid


def delete_entry(store, history, eid):
    """Remove one entry by id, keeping the pre-delete snapshot."""
    index = store.find_index(eid)
    if index < 0:
        return "ERR NOTFOUND %d" % eid
    history.push(store.snapshot())
    removed = store.remove_at(index)
    return "OK %d" % removed.eid


def set_limit(store, history, limit):
    """Set the monthly budget limit in cents."""
    history.push(store.snapshot())
    store.limit = limit
    return "OK %d" % store.limit


def undo(store, history):
    """Roll back to the most recent snapshot, or report empty state."""
    snap = history.pop()
    if snap is None:
        return "ERR STATE"
    store.restore(snap)
    return "OK undo %d" % store.count()
