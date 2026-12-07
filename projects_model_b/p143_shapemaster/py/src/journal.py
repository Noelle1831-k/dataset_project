"""Revision journal with snapshot recording and rewind replay."""
from lexer import LexError


class JournalLog:
    """A linear history whose head is always the live composition."""

    def __init__(self):
        self._snapshots = [[]]
        self._labels = ["INIT"]

    def revision(self):
        """Current zero-based revision number."""
        return len(self._snapshots) - 1

    def record(self, registry, label):
        """Append the post-mutation state and return its revision."""
        self._snapshots.append(registry.snapshot())
        self._labels.append(label)
        return self.revision()

    def rollback(self, registry, steps):
        """Rewind by exact steps and discard superseded future states."""
        if steps < 1:
            raise LexError("RANGE")
        target = self.revision() - steps
        if target < 0:
            raise LexError("RANGE")
        snapshot = self._snapshots[target]
        registry.restore(snapshot)
        self._snapshots = self._snapshots[:target + 1]
        self._labels = self._labels[:target + 1]
        return target

    def last_label(self):
        """Label of the current snapshot, useful for diagnostics."""
        return self._labels[-1]
