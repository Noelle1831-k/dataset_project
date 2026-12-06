"""Undo journal for the three collection mutations."""


def record(history, action, ident, notes):
    """Push an inverse-ready journal entry onto the stack."""
    saved = None if notes is None else list(notes)
    history.append({"action": action, "id": ident, "notes": saved})


def undo(history, store):
    """Replay the most recent inverse mutation, or return None when empty."""
    if len(history) == 0:
        return None
    entry = history.pop()
    action = entry["action"]
    ident = entry["id"]
    saved = entry["notes"]
    if action == "ADD":
        store.remove(ident)
    elif action == "UPDATE":
        store.update(ident, saved)
    elif action == "DELETE":
        store.insert(ident, saved)
    else:
        return None
    return action, ident


def depth(history):
    """Expose the number of undoable actions."""
    return len(history)


def clear(history):
    """Discard all journal entries."""
    history[:] = []
