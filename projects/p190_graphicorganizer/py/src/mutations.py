"""State transitions for add, update, and delete operations."""


def add_element(store, history, item):
    """Insert a new element, rejecting duplicate ids."""
    if store.has(item["id"]):
        return "EXISTS"
    store.put(item)
    history.record_add(item["id"])
    return None


def update_element(store, history, item):
    """Replace every mutable field while preserving an undo snapshot."""
    old = store.get(item["id"])
    if old is None:
        return "NOT_FOUND"
    history.record_update(old)
    store.put(item)
    return None


def delete_element(store, history, ident):
    """Remove an element and retain enough state for exact restoration."""
    old = store.get(ident)
    if old is None:
        return "NOT_FOUND"
    history.record_delete(old)
    store.remove(ident)
    return None


def apply_undo(store, history):
    """Replay the newest inverse transition; None means nothing to undo."""
    entry = history.pop_entry()
    if entry is None:
        return None
    operation = entry["op"]
    ident = entry["id"]
    if operation == "ADD":
        store.remove(ident)
    elif operation == "UPDATE":
        store.put(entry["item"])
    elif operation == "DELETE":
        store.put(entry["item"])
    return (operation, ident)
