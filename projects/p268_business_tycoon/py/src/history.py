"""Bounded undo stack holding full company snapshots."""

from parser import Err

MAX_HISTORY = 128


class History:
    """FIFO-bounded stack of deep-copied states, newest last."""

    def __init__(self):
        self.snaps = []

    def clear(self):
        """Drop every recorded snapshot (used by INIT)."""
        self.snaps = []

    def push(self, state):
        """Record the pre-mutation state, evicting the oldest entry when full."""
        if len(self.snaps) >= MAX_HISTORY:
            self.snaps.pop(0)
        self.snaps.append(state.clone())

    def pop(self):
        """Return the newest snapshot or None when nothing is recorded."""
        if len(self.snaps) == 0:
            return None
        return self.snaps.pop()

    def depth(self):
        """Number of rollback points currently available."""
        return len(self.snaps)


def undo(state, history, toks):
    """Roll the company back to the snapshot preceding the last mutation."""
    if len(toks) != 1:
        raise Err("SYNTAX")
    snap = history.pop()
    if snap is None:
        raise Err("UNDO_EMPTY")
    state.restore(snap)
    return ["OK UNDO %d" % history.depth()]
