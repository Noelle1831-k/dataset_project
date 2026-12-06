"""Inverse replay of the mutation journal for the UNDO command."""

def pending(store):
    return len(store.journal)

def restore(store, action):
    """Apply the inverse of one recorded action to the catalog."""
    if action.kind == "ADD":
        store.drop(action.star.sid)
        return True
    if action.kind == "DEL":
        store.put(action.star.clone())
        return True
    if action.kind == "UPDATE":
        if action.previous is None:
            return False
        store.put(action.previous.clone())
        return True
    return False

def undo(store, count):
    """Roll back up to count mutations; returns the number actually applied."""
    applied = 0
    while applied < count and len(store.journal) > 0:
        action = store.journal.pop()
        if not restore(store, action):
            continue
        applied += 1
    return applied

def rollback_all(store):
    """Drain the journal completely, used by tests and batch resets."""
    total = 0
    while len(store.journal) > 0:
        action = store.journal.pop()
        if restore(store, action):
            total += 1
    return total
