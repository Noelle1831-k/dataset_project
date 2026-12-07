"""Bounded snapshot stack providing whole-state undo."""

import store as store_mod


def prune(store):
    """Drop oldest snapshots so the stack never exceeds the cap."""
    overflow = len(store.history) - store_mod.MAX_HISTORY
    while overflow > 0:
        store.history.pop(0)
        overflow -= 1


def push(store):
    """Record the pre-mutation state before any state transition."""
    store.history.append(store.snapshot())
    prune(store)


def depth(store):
    return len(store.history)


def can_undo(store):
    return len(store.history) > 0


def rewind(store, target):
    """Replay snapshots until the stack shrinks to the target depth."""
    while len(store.history) > target:
        snap = store.history.pop()
        store.restore(snap)
    return len(store.history)


def undo(store):
    """Restore the most recent snapshot and report remaining depth."""
    if not can_undo(store):
        return ["ERR EMPTY"]
    remaining = rewind(store, depth(store) - 1)
    return ["OK UNDO %d" % remaining]
