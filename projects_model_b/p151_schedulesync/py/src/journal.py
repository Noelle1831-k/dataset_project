"""Transactional snapshot history and deterministic rollback replay."""
from registry import Registry


class JournalLog:
    """Stack of complete pre-mutation registry snapshots."""

    def __init__(self):
        self.snapshots = []

    def depth(self):
        return len(self.snapshots)

    def capture(self, registry):
        self.snapshots.append(registry.snapshot())

    def rollback(self, registry, steps):
        """Restore the snapshot `steps` mutations back; return success."""
        if steps <= 0 or len(self.snapshots) < steps:
            return False
        state = self.snapshots[-steps]
        registry.restore(state)
        del self.snapshots[-steps:]
        return True

    def clear(self):
        self.snapshots = []

    def replay_depths(self):
        return [index + 1 for index in range(len(self.snapshots))]
