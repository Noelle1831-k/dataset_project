"""Snapshot journal used for multi-step undo and rollback replay."""

MAX_SNAPSHOTS = 2000


class JournalLog:
    """LIFO collection of pre-swap registry snapshots."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def record(self, snapshot):
        """Append a pre-swap snapshot to the replay log."""
        if len(self.entries) >= MAX_SNAPSHOTS:
            self.entries.pop(0)
        self.entries.append(snapshot)

    def restore(self, registry):
        """Replay the newest snapshot, returning False when none remains."""
        if not self.entries:
            return False
        snapshot = self.entries.pop()
        registry.restore(snapshot)
        return True

    def depth(self):
        return len(self.entries)
