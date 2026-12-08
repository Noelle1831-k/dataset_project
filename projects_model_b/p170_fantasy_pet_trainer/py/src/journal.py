"""Bounded transaction journal that stores pre-mutation snapshots."""

HISTORY_CAP = 512


class JournalLog:
    """Undo stack used by ROLLBACK without recording its own undo step."""

    def __init__(self):
        self.snapshots = []

    def depth(self):
        return len(self.snapshots)

    def record(self, registry):
        """Capture the state immediately before a state-changing command."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > HISTORY_CAP:
            self.snapshots.pop(0)

    def can_rollback(self, steps):
        return 1 <= steps <= len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore n prior snapshots, newest first; failure changes nothing."""
        if not self.can_rollback(steps):
            return False
        for _ in range(steps):
            registry.restore(self.snapshots.pop())
        return True
