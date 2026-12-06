"""Snapshot undo stack: every accepted mutation pushes one frozen frame."""

from store import Store

MAX_FRAMES = 32


class UndoStack:
    """Bounded LIFO history of whole-store snapshots."""

    def __init__(self, limit=MAX_FRAMES):
        self.limit = limit
        self.frames = []

    def push(self, store):
        """Freeze the pre-mutation state before a transition is applied."""
        frame = store.clone()
        self.frames.append(frame)
        if len(self.frames) > self.limit:
            self.frames = self.frames[1:]
        return len(self.frames)

    def empty(self):
        return len(self.frames) == 0

    def undo(self):
        """Pop and return the most recent frozen state, or None."""
        if not self.frames:
            return None
        frame = self.frames.pop()
        return frame

    def depth(self):
        return len(self.frames)

    def clear(self):
        self.frames = []


def restore(store, frame):
    """Install a frozen snapshot as the live store, returning it."""
    if frame is None:
        return store
    fresh = Store()
    for sid in frame.segments:
        fresh.segments[sid] = frame.segments[sid].clone()
    fresh.obs_total = frame.obs_total
    fresh.inc_total = frame.inc_total
    return fresh
