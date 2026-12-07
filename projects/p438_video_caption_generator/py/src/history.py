"""Bounded undo stack that stores full-registry snapshots."""

import store as store_mod

UNDO_LIMIT = 64


class History:
    __slots__ = ("limit", "frames")

    def __init__(self, limit=UNDO_LIMIT):
        self.limit = limit
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, store):
        """Record the pre-mutation state, evicting the oldest frame."""
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(store_mod.clone_store(store))
        return self.depth()

    def discard(self):
        """Forget the newest frame after a rejected mutation."""
        if self.frames:
            self.frames.pop()
        return self.depth()

    def undo(self, store):
        """Restore the newest frame; -1 signals an empty stack."""
        if not self.frames:
            return -1
        frame = self.frames.pop()
        store_mod.restore_store(store, frame)
        return self.depth()


def handle_undo(store, history):
    remaining = history.undo(store)
    if remaining < 0:
        return ["ERR UNDO_EMPTY"]
    return [f"OK UNDO {remaining}"]
