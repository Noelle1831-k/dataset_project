"""Bounded undo stack holding full pre-mutation world snapshots."""

import store

HISTORY_LIMIT = 64


def make_history():
    return []


def depth(stack):
    return len(stack)


def push(stack, world):
    """Record the world before a mutation; drop the oldest entry past the cap."""
    snap = store.snapshot(world)
    stack.append(snap)
    if len(stack) > HISTORY_LIMIT:
        del stack[0]


def pop(stack):
    if not stack:
        return None
    return stack.pop()


def undo(world, stack):
    if not stack:
        return "ERR UNDO_EMPTY"
    snap = stack.pop()
    store.restore(world, snap)
    return "OK UNDO restored=%d" % len(stack)


def clear(stack):
    while len(stack) > 0:
        stack.pop()
