"""Undo stack with bounded retention."""

MAX_HISTORY = 4096


def new_history():
    """Empty undo stack."""
    return []


def push(history, action):
    """Append an inverse action, trimming the oldest when full."""
    history.append(action)
    if len(history) > MAX_HISTORY:
        overflow = len(history) - MAX_HISTORY
        del history[0:overflow]


def depth(history):
    """Current stack size."""
    return len(history)


def is_empty(history):
    """True when nothing can be undone."""
    return len(history) == 0


def pop(history):
    """Remove and return the newest action, or None."""
    if not history:
        return None
    return history.pop()


def undo_last(history, applier):
    """Revert exactly one action; returns count reverted (0 or 1)."""
    action = pop(history)
    if action is None:
        return 0
    if not applier(action):
        return 0
    return 1


def snapshot(history, limit):
    """Read-only tail view used by diagnostics."""
    if limit <= 0:
        return []
    total = len(history)
    start = total - limit
    if start < 0:
        start = 0
    out = []
    i = start
    while i < total:
        out.append(history[i])
        i += 1
    return out


def clear(history):
    """Drop all recorded actions."""
    del history[:]
    return 0
