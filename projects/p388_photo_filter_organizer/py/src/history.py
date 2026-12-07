"""Bounded snapshot stack providing one-command undo and rollback."""

from store import clone_filters

MAX_HISTORY = 64


def new_history():
    return []


def history_push(history, store):
    """Record a deep snapshot before a mutation; drop the oldest on overflow."""
    if len(history) >= MAX_HISTORY:
        history.pop(0)
    history.append(clone_filters(store))


def history_count(history):
    return len(history)


def history_undo(history, store):
    """Restore the latest snapshot in place and return the remaining depth."""
    if not history:
        return None
    snapshot = history.pop()
    store.clear()
    store.extend(snapshot)
    return len(history)
