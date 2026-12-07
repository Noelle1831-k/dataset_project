"""Bounded snapshot history for rollback of layered edits."""

from .store import MAX_HISTORY


def remember(doodle):
    snapshot = doodle.snapshot()
    if len(doodle.history) >= MAX_HISTORY:
        trimmed = doodle.history[1:]
        trimmed.append(snapshot)
        doodle.history = trimmed
        return
    doodle.history.append(snapshot)


def undo(doodle):
    count = len(doodle.history)
    if count == 0:
        return "EMPTY_HISTORY"
    index = count - 1
    snapshot = doodle.history[index]
    doodle.history = doodle.history[:index]
    doodle.restore(snapshot)
    return None


def depth(doodle):
    total = 0
    for item in doodle.history:
        if item is not None:
            total += 1
    return total
