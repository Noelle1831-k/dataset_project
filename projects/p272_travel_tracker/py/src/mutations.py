"""Mutation transitions and their invariant checks."""

import parser


def apply_add(store, history, trip):
    """Insert a fresh trip and record its inverse action."""
    if store.has(trip["id"]):
        return "ERR DUP"
    store.add(dict(trip))
    history.push("ADD", trip)
    return None


def apply_update(store, history, tid, field, value):
    """Replace one field, preserving the prior snapshot on the undo stack."""
    current = store.get(tid)
    if current is None:
        return "ERR NOTFOUND"
    history.push("RESTORE", current)
    updated = dict(current)
    updated[field] = value
    store.put(updated)
    return None


def apply_delete(store, history, tid):
    """Remove a trip; the recorded snapshot makes the deletion reversible."""
    current = store.get(tid)
    if current is None:
        return "ERR NOTFOUND"
    history.push("RESTORE", current)
    store.remove(tid)
    return None


def route_update(store, history, argv):
    """Handle the UPDATE surface: id, field and validated value."""
    if len(argv) != 3:
        return "ERR SYNTAX"
    tid, field, token = argv
    if field not in parser.FIELDS:
        return "ERR ARG"
    value, error = parser.validate_field(field, token)
    if error is not None:
        return error
    return apply_update(store, history, tid, field, value)


def route_delete(store, history, argv):
    if len(argv) != 1:
        return "ERR SYNTAX"
    if not parser.valid_name(argv[0], 16):
        return "ERR NOTFOUND"
    return apply_delete(store, history, argv[0])
