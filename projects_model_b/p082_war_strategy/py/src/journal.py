"""Snapshot journal with atomic multi-step battlefield rollback."""

from lexer import optional_int


class JournalLog:
    """Bounded LIFO history of complete pre-mutation state images."""

    def __init__(self, capacity=512):
        self.frames = []
        self.capacity = capacity

    def capture(self, registry, turn):
        """Record an independent clone of the current world state."""
        items = [territory.clone() for territory in registry.all_items()]
        self.frames.append((turn, items))
        if len(self.frames) > self.capacity:
            self.frames.pop(0)

    def undo(self, args):
        """Pop n frames atomically and return the oldest restored image."""
        n = optional_int(args, "n", 1, 1, 1000)
        if n > len(self.frames):
            return None
        restored = None
        for _ in range(n):
            restored = self.frames.pop()
        return restored

    def clear(self):
        """Forget every recorded frame after INIT."""
        self.frames = []

    def size(self):
        """Return the number of available rollback frames."""
        return len(self.frames)
