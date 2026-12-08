"""Mutation journal and snapshot rollback stack."""
from domain import clone_task


class JournalLog:
    """LIFO store of pre-mutation repository snapshots."""

    def __init__(self):
        self.snapshots = []

    def push(self, snapshot):
        """Record the state immediately before a mutation."""
        self.snapshots.append([clone_task(task) for task in snapshot])

    def size(self):
        """Number of undo entries currently available."""
        return len(self.snapshots)

    def rollback(self, amount):
        """Restore and consume the newest amount snapshots."""
        if amount < 1 or amount > len(self.snapshots):
            return None
        index = len(self.snapshots) - amount
        snapshot = self.snapshots[index]
        del self.snapshots[index:]
        return snapshot

    def clear(self):
        """Discard history, used only when restoring a clean engine."""
        self.snapshots = []
