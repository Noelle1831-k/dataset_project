"""Snapshot journal and rollback replay for progression mutations."""

from domain import clone_chords


class JournalLog:
    """Maintains immutable whole-state checkpoints."""

    __slots__ = ("snapshots",)

    def __init__(self):
        self.snapshots = []

    def reset(self, initial):
        self.snapshots = [clone_chords(initial)]

    def commit(self, state):
        """Append a post-mutation checkpoint."""
        self.snapshots.append(clone_chords(state))

    def depth(self):
        return max(0, len(self.snapshots) - 1)

    def rollback(self, registry, steps):
        """Restore an older checkpoint and discard newer branches."""
        target = len(self.snapshots) - 1 - steps
        if target < 0:
            return None
        state = clone_chords(self.snapshots[target])
        del self.snapshots[target + 1:]
        registry.restore(state)
        return registry.count()
