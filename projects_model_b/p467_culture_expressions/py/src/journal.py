"""Bounded undo journal holding pre-mutation snapshots."""

MAX_FRAMES = 256


class Journal:
    def __init__(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def empty(self):
        return len(self.frames) == 0

    def checkpoint(self):
        return len(self.frames)

    def record(self, registry):
        if len(self.frames) >= MAX_FRAMES:
            self.frames.pop(0)
        self.frames.append(registry.snapshot())

    def rollback(self, registry, count):
        frame = self.frames[-count]
        del self.frames[-count:]
        registry.restore(frame)
        return count
