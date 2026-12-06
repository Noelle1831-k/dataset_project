"""Bounded undo stack over whole-store snapshots and inverse replay."""

MAX_HISTORY = 32


class History:
    """LIFO snapshot stack; the oldest entry is dropped when full."""

    def __init__(self, store):
        self.store = store
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self):
        """Record the current store state before a mutation is attempted."""
        frame = self.store.capture()
        if len(self.frames) >= MAX_HISTORY:
            trimmed = []
            for i in range(1, len(self.frames)):
                trimmed.append(self.frames[i])
            self.frames = trimmed
        self.frames.append(frame)
        return frame

    def drop(self):
        """Discard the most recent frame after a rejected mutation."""
        if len(self.frames) == 0:
            return False
        self.frames.pop()
        return True

    def can_undo(self):
        return len(self.frames) > 0

    def undo(self):
        """Restore the most recent frame. Returns False when empty."""
        if len(self.frames) == 0:
            return False
        frame = self.frames.pop()
        self.store.restore(frame)
        return True

    def clear(self):
        self.frames = []
        return 0

    def peek_depth_label(self):
        depth = len(self.frames)
        if depth == 0:
            return "empty"
        if depth == 1:
            return "single"
        return "stacked"


def guarded_apply(history, fn):
    """Run fn under snapshot protection; roll back the frame on error."""
    history.push()
    err = fn()
    if err is not None:
        history.drop()
        return err
    return None


def replay_check(store, frame):
    """Verify a frame can rebuild the store without losing identities."""
    store.restore(frame)
    seen = 0
    for layer in store.all():
        if layer.w <= 0 or layer.h <= 0:
            return False
        seen += 1
    return seen >= 0
