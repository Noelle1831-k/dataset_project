"""Bounded undo history and inverse state replay."""

HISTORY_LIMIT = 64


def push(store, record):
    """Record an inverse operation, evicting the oldest beyond the limit."""
    store.history.append(record)
    while len(store.history) > HISTORY_LIMIT:
        store.history.pop(0)


def pop(store):
    """Return the newest inverse record or None when history is empty."""
    if len(store.history) == 0:
        return None
    return store.history.pop()


def apply_inverse(store, record):
    """Replay one inverse record against the store."""
    kind = record["kind"]
    if kind == "ADD":
        store.remove(record["id"])
        return
    if kind == "UPDATE":
        store.put(record["id"], record["cat"], record["amount"], record["date"])
        return
    if kind == "DEL":
        store.put(record["id"], record["cat"], record["amount"], record["date"])
        return
    if record["had"]:
        store.set_budget(record["cat"], record["prev"])
    else:
        store.drop_budget(record["cat"])
