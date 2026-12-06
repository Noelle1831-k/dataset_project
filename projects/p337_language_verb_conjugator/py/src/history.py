"""Undo stack holding pre-images of every applied mutation."""


class History(object):
    """LIFO journal; each frame stores the affected verb before the change."""

    def __init__(self):
        self.frames = []
        self.depth_limit = 4096

    def record(self, entry):
        if entry is None:
            return False
        if len(self.frames) >= self.depth_limit:
            del self.frames[0]
        self.frames.append(entry)
        return True

    def empty(self):
        return len(self.frames) == 0

    def size(self):
        return len(self.frames)

    def undo(self, store):
        """Replay the inverse of the newest frame; returns the reverted op."""
        if not self.frames:
            return None
        entry = self.frames.pop()
        prev = entry["prev"]
        vid = entry["id"]
        if prev is None:
            store.remove(vid)
        else:
            store.put(prev.clone())
        return entry

    def drain(self):
        while not self.empty():
            self.frames.pop()
