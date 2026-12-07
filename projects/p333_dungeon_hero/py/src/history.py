"""Rollback stack built from whole-world snapshots."""

from parser import MAX_HISTORY
from store import restore, snapshot


def depth(state):
    """Number of undoable actions currently recorded."""
    return len(state["history"])


def push(state):
    """Record the pre-action world, dropping the oldest entry on overflow."""
    if state["hero"] is None:
        return
    snaps = state["history"]
    if len(snaps) >= MAX_HISTORY:
        snaps.pop(0)
    snaps.append(snapshot(state))


def undo(state, steps):
    """Restore up to `steps` snapshots and report the count actually replayed."""
    snaps = state["history"]
    if len(snaps) == 0:
        return 0
    actual = steps
    if actual > len(snaps):
        actual = len(snaps)
    target = None
    remaining = actual
    while remaining > 0:
        target = snaps.pop()
        remaining -= 1
    if target is not None:
        restore(state, target)
    return actual
