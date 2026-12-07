"""Undo stack: a full kingdom snapshot is pushed before every mutation."""

import store


def push(kingdom):
    if len(kingdom.history) >= store.MAX_HISTORY:
        kingdom.history.pop(0)
    kingdom.history.append(kingdom.snapshot())


def depth(kingdom):
    return len(kingdom.history)


def undo(kingdom, steps):
    available = len(kingdom.history)
    if available == 0:
        return 0
    count = steps
    if count > available:
        count = available
    restored = None
    while count > 0:
        restored = kingdom.history.pop()
        count -= 1
    kingdom.restore(restored)
    return steps if steps < available else available
