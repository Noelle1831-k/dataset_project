"""Bounded snapshot history used by the UNDO command."""

MAX_HISTORY = 64


def record(history, state, action):
    """Store a full pre-mutation snapshot and evict the oldest entry."""
    if len(history) >= MAX_HISTORY:
        history.pop(0)
    history.append({"action": action, "snapshot": state.clone()})


def undo(history):
    """Pop the latest snapshot and return both its action and state."""
    if not history:
        return None
    entry = history.pop()
    return entry["action"], entry["snapshot"]


def history_size(history):
    return len(history)


def last_action(history):
    if not history:
        return "NONE"
    return history[-1]["action"]


def clear(history):
    del history[:]
