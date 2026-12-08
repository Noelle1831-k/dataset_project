"""Bounded transaction journal and snapshot replay for rollback support."""


class Journal:
    """Keep the most recent pre-mutation snapshots in a deterministic deque."""

    def __init__(self, capacity=128):
        self.capacity = capacity
        self.entries = []

    def clear(self):
        """Drop all history, normally when a new run is initialized."""
        self.entries = []

    def record(self, snapshot):
        """Append a checkpoint and evict the oldest beyond capacity."""
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append(snapshot)

    def rollback(self, registry, steps):
        """Pop n checkpoints, restore the last one, and truncate later history."""
        if steps < 1 or steps > len(self.entries):
            return False
        chosen = None
        for _ in range(steps):
            chosen = self.entries.pop()
        registry.restore(chosen)
        return True

    def depth(self):
        """Expose the current number of replayable transitions."""
        return len(self.entries)
