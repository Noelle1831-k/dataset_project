"""Mutation journal, snapshots, and rollback replay."""


class JournalLog:
    """A bounded stack of pre-mutation registry snapshots."""

    def __init__(self, capacity=4096):
        self.capacity = capacity
        self.snapshots = []

    def record(self, registry):
        """Record the state immediately before a successful mutation."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > self.capacity:
            del self.snapshots[0]

    def depth(self):
        """Number of restore points currently retained."""
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore up to ``steps`` snapshots in reverse chronological order."""
        actual = min(steps, len(self.snapshots))
        for _ in range(actual):
            registry.restore(self.snapshots.pop())
        return actual
