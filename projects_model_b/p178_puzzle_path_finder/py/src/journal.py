"""Transaction journal: bounded snapshot stack used for rollback replay."""

MAX_DEPTH = 64


class JournalLog:
    """LIFO snapshot store with a hard depth cap."""

    def __init__(self, capacity=MAX_DEPTH):
        self.capacity = capacity
        self.entries = []

    def clear(self):
        """Drop every recorded snapshot."""
        self.entries = []

    def push(self, snapshot):
        """Record one snapshot, evicting the oldest when full."""
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append(snapshot)

    def pop(self):
        """Remove and return the newest snapshot, or None when empty."""
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        return len(self.entries)

    def replay(self, steps):
        """Pop up to `steps` snapshots and return the newest restored one."""
        restored = None
        taken = 0
        while taken < steps and self.entries:
            restored = self.entries.pop()
            taken += 1
        return (taken, restored)
