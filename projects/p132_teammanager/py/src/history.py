"""Bounded undo stack holding full pre-mutation state snapshots."""

import store

MAX_DEPTH = 100
_snapshots = []


def reset():
    """Forget every recorded snapshot (used by INIT)."""
    del _snapshots[:]


def push(state):
    """Clone the live state before a successful mutation."""
    _snapshots.append(store.clone_state(state))
    while len(_snapshots) > MAX_DEPTH:
        _snapshots.pop(0)


def restore(state, snapshot):
    """Overwrite the live state in place so main's reference stays valid."""
    state.clear()
    state.update(snapshot)
    return len(state["players"])


def pop():
    """Return the most recent snapshot, or None when nothing is recorded."""
    if not _snapshots:
        return None
    return _snapshots.pop()


def depth():
    return len(_snapshots)
