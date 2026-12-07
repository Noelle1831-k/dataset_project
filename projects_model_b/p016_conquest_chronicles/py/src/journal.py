"""Transaction journal with full-state snapshot and rollback replay."""

from domain import DomainError

MAX_HISTORY = 1000


class JournalLog:
    """Records pre-mutation snapshots and restores them on demand."""

    def __init__(self):
        self.snapshots = []

    def __len__(self):
        return len(self.snapshots)

    def record(self, registry):
        """Capture state immediately before a successful mutation."""
        self.snapshots.append(registry.capture())
        if len(self.snapshots) > MAX_HISTORY:
            self.snapshots.pop(0)

    def rollback(self, registry, steps):
        """Replay exactly steps snapshots backwards."""
        if steps < 0 or steps > len(self.snapshots):
            raise DomainError("RANGE")
        for _ in range(steps):
            registry.restore(self.snapshots.pop())
        return len(self.snapshots)
