"""Mutation journal with clone snapshots and deterministic replay."""

from lexer import CommandError


class JournalLog:
    """A bounded-by-use stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.snapshots = []

    def remember(self, repository):
        """Push a detached state image before a successful mutation."""
        self.snapshots.append(repository.snapshot())

    def available(self):
        """Number of undo checkpoints currently held."""
        return len(self.snapshots)

    def rollback(self, repository, count):
        """Pop count snapshots and restore the earliest selected state."""
        target = self.snapshots[-count]
        self.snapshots = self.snapshots[:-count]
        repository.restore(target)

    def clear(self):
        """Discard all checkpoints (used by explicit reset flows)."""
        self.snapshots = []
