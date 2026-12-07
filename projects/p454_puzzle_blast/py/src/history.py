"""Bounded undo stack storing complete pre-move snapshots."""

from store import snapshot, restore

UNDO_LIMIT = 64


def record(game, saved=None):
    """Push a pre-move copy, dropping the oldest entry when the stack is full."""
    if saved is None:
        saved = snapshot(game)
    history = game["history"]
    history.append(saved)
    if len(history) > UNDO_LIMIT:
        history.pop(0)
    return len(history)


def undo(game):
    """Restore the latest snapshot and return it, or None when unavailable."""
    history = game["history"]
    if len(history) == 0:
        return None
    saved = history.pop()
    restore(game, saved)
    return saved


def can_undo(game):
    """Cheap predicate used by diagnostics without exposing stack internals."""
    return len(game["history"]) > 0
