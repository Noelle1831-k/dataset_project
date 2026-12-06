"""Snapshot stack powering single-step rollback of every mutation."""

import store


def push(state):
    """Record the current payload before a mutation is applied."""
    snap = store.snapshot(state)
    if len(state.history) >= store.MAX_HISTORY:
        state.history.pop(0)
    state.history.append(snap)
    return len(state.history)


def undo(state):
    """Restore the most recent snapshot; returns an error code or None."""
    if len(state.history) == 0:
        return "ERR EMPTY"
    snap = state.history.pop()
    store.restore(state, snap)
    return None


def depth(state):
    return len(state.history)


def peek_tick(state):
    """Tick value stored in the newest snapshot, or the live tick when empty."""
    if len(state.history) == 0:
        return state.tick
    return state.history[-1]["tick"]
