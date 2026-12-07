"""Append-only transaction history and reverse replay for QuickLearn."""


class JournalLog:
    """Stores inverse snapshots so mutations can be reverted safely."""

    def __init__(self):
        self._records = []

    def record(self, kind, before, after):
        """Append one mutation snapshot pair."""
        self._records.append((kind, before, after))

    def empty(self):
        """Report whether undo history is exhausted."""
        return not self._records

    def depth(self):
        """Return the number of available undo records."""
        return len(self._records)

    def undo(self, repository, steps):
        """Replay up to ``steps`` inverse snapshots in reverse order."""
        reverted = []
        while steps > 0 and self._records:
            kind, before, after = self._records.pop()
            if before is None:
                repository.remove(after.id)
                reverted.append(after.id)
            else:
                repository.replace(before)
                reverted.append(before.id)
            steps -= 1
        return reverted
