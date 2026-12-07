"""Snapshot based undo history with a bounded frame stack."""

from store import restore, snapshot

HISTORY_CAPACITY = 32


def depth(state):
    return len(state["history"])


def push(state):
    """Record the current shape table before a mutation is applied."""
    frame = snapshot(state)
    stack = state["history"]
    if len(stack) >= HISTORY_CAPACITY:
        stack.pop(0)
    stack.append(frame)
    return len(stack)


def undo(state):
    """Pop one frame and restore it; return the remaining depth or -1."""
    stack = state["history"]
    if len(stack) == 0:
        return -1
    frame = stack.pop()
    restore(state, frame)
    return len(stack)


def clear(state):
    frames = state["history"]
    popped = 0
    while len(frames) > 0:
        frames.pop(0)
        popped += 1
    return popped
