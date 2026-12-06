"""State transitions for note collections, each recording an inverse action."""

from history import record


def add_session(store, history, ident, notes):
    """Insert a new collection unless the identifier already exists."""
    if store.has(ident):
        return "ID_EXISTS"
    if not store.insert(ident, notes):
        return "ID_EXISTS"
    record(history, "ADD", ident, None)
    return None


def update_session(store, history, ident, notes):
    """Replace notes while preserving the previous value for rollback."""
    old_session = store.get(ident)
    if old_session is None:
        return "NO_ID"
    previous = list(old_session.notes)
    if not store.update(ident, notes):
        return "NO_ID"
    record(history, "UPDATE", ident, previous)
    return None


def delete_session(store, history, ident):
    """Delete an existing collection and remember its notes."""
    previous = store.remove(ident)
    if previous is None:
        return "NO_ID"
    record(history, "DELETE", ident, previous)
    return None
