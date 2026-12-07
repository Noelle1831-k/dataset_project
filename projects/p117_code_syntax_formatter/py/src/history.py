"""Undo/rollback snapshots for buffer mutations."""

import store

MAX_DEPTH = 64


def push(b):
    """Record a snapshot before mutating; cap the undo depth."""
    b.stack.append((list(b.lines), b.rev))
    if len(b.stack) > MAX_DEPTH:
        b.stack.pop(0)


def depth(b):
    return len(b.stack)


def undo(e, bid, n):
    """Roll back n snapshots and report the restored revision."""
    b = store.get_buffer(e, bid)
    if b is None:
        return (False, "NO_BUF", 0, 0)
    if n < 1 or n > MAX_DEPTH:
        return (False, "RANGE", 0, 0)
    if n > len(b.stack):
        return (False, "NO_HISTORY", 0, 0)
    step = 0
    while step < n:
        snap = b.stack.pop()
        b.lines = list(snap[0])
        b.rev = snap[1]
        step += 1
    return (True, "", b.rev, len(b.lines))
