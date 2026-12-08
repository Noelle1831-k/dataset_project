"""Snapshot journal supporting deterministic rollback replay."""

MAX_DEPTH = 1000


class Journal:
    """LIFO stack of complete pre-mutation registry snapshots."""

    def __init__(self, registry):
        self.registry = registry
        self.snapshots = []

    def record(self):
        """Capture the state that a mutation is about to replace."""
        self.snapshots.append(self.registry.clone())
        if len(self.snapshots) > MAX_DEPTH:
            self.snapshots.pop(0)

    def rollback(self, steps):
        """Replay up to steps snapshots and report how many were applied."""
        applied = 0
        while applied < steps and self.snapshots:
            state = self.snapshots.pop()
            self.registry.restore(state)
            applied += 1
        return applied

    def depth(self):
        return len(self.snapshots)
