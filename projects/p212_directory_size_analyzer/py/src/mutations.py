"""State transitions for add, update, delete and owner purge."""

from store import Dir


def apply_add(store, history, did, name, size, owner, depth):
    """Insert one directory, remembering how to reverse the insertion."""
    if store.has(did):
        return "ERR DUP_ID"
    if store.is_full():
        return "ERR CAPACITY"
    record = Dir(did, name, size, owner, depth)
    store.insert(record)
    history.push({"kind": "ADD", "id": did})
    return "OK ADDED %d" % did


def apply_update(store, history, did, size):
    """Overwrite the byte count of an existing directory."""
    record = store.find(did)
    if record is None:
        return "ERR NOT_FOUND"
    previous = record.size
    record.size = size
    history.push({"kind": "UPDATE", "id": did, "before": previous})
    return "OK UPDATED %d %d %d" % (did, previous, size)


def apply_delete(store, history, did):
    """Remove a directory and keep a full snapshot for undo."""
    record = store.find(did)
    if record is None:
        return "ERR NOT_FOUND"
    saved = record.clone()
    store.drop(did)
    history.push({"kind": "DEL", "id": did, "record": saved})
    return "OK DELETED %d" % did


def apply_purge(store, history, owner):
    """Delete every directory of one owner as a single undoable action."""
    victims = store.owner_index(owner)
    if len(victims) == 0:
        return "ERR NOT_FOUND"
    for record in victims:
        store.drop(record.id)
    history.push({"kind": "PURGE", "owner": owner, "records": victims})
    return "OK PURGED %s %d" % (owner, len(victims))
