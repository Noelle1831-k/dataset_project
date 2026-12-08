"""Transaction journal storing complete pre-mutation registry snapshots."""

from registry import Repository


class JournalLog:
    """Bounded undo history with labelled snapshot frames."""

    def __init__(self, limit=512):
        self.limit = limit
        self.snapshots = []
        self.labels = []

    def record(self, label, repository):
        """Append the state that existed immediately before a mutation."""
        if len(self.snapshots) >= self.limit:
            self.snapshots.pop(0)
            self.labels.pop(0)
        self.snapshots.append(repository.snapshot())
        self.labels.append(label)

    def size(self):
        """Current number of undoable frames."""
        return len(self.snapshots)

    def rewind(self, repository, steps):
        """Restore the state before the requested number of mutations."""
        if steps < 0 or steps > len(self.snapshots):
            return False
        target = None
        for _ in range(steps):
            target = self.snapshots.pop()
            self.labels.pop()
        if steps > 0:
            repository.restore(target)
        return True
