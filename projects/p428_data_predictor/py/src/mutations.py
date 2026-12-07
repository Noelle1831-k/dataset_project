"""Validated state transitions for records."""

from store import Row, CAPACITY


def add_record(store, history, record_id, x1, x2, y):
    """Insert a record and remember the reversible transition."""
    if store.find(record_id) is not None:
        return "ERR DUP"
    if store.size() >= CAPACITY:
        return "ERR CAP"
    row = Row(record_id, x1, x2, y)
    if not store.add(row):
        return "ERR CAP"
    history.record_add(record_id)
    return None


def update_record(store, history, record_id, x1, x2, y):
    """Replace a record after preserving its previous value in history."""
    old = store.find(record_id)
    if old is None:
        return "ERR ID"
    history.record_update(old)
    row = Row(record_id, x1, x2, y)
    if not store.replace(row):
        return "ERR ID"
    return None


def delete_record(store, history, record_id):
    """Delete a record while retaining the row needed for undo."""
    old = store.find(record_id)
    if old is None:
        return "ERR ID"
    history.record_delete(old)
    removed = store.remove(record_id)
    if removed is None:
        return "ERR ID"
    return None


def apply_code(success):
    """Translate a successful transition to its protocol reply."""
    return "OK" if success else "ERR STATE"
