"""Bounded snapshot journal supporting deterministic multi-step rollback."""

MAX_HISTORY = 200


class Journal:
    """Stores pre-mutation snapshots and restores them by relative depth."""

    def __init__(self):
        self.snapshots = []

    def reset(self):
        """Forget every transaction snapshot."""
        self.snapshots = []

    def record(self, registry):
        """Record the state immediately before a successful mutation."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > MAX_HISTORY:
            self.snapshots.pop(0)

    def rollback(self, registry, steps):
        """Restore the state preceding the last `steps` mutations."""
        if steps <= 0 or steps > len(self.snapshots):
            return False
        target = len(self.snapshots) - steps
        registry.restore(self.snapshots[target])
        del self.snapshots[target:]
        return True

    def depth(self):
        """Expose the number of reversible mutations for diagnostics."""
        return len(self.snapshots)
