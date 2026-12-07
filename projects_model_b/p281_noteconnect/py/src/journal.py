"""Snapshot journal used to replay notebook rollbacks."""

from domain import clone_notes


class JournalError(Exception):
    """Journal operation failure with a protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Journal:
    """A bounded stack of immutable full-state snapshots."""

    def __init__(self, limit=10000):
        self.history = []
        self.limit = limit

    def record(self, notes):
        """Capture state immediately before a mutation."""
        self.history.append(clone_notes(notes))
        if len(self.history) > self.limit:
            self.history.pop(0)

    def depth(self):
        """Return the number of replayable mutations."""
        return len(self.history)

    def rollback(self, steps, registry):
        """Restore the state preceding the latest `steps` mutations."""
        if steps < 1 or steps > len(self.history):
            raise JournalError("RANGE")
        target = self.history[-steps]
        del self.history[-steps:]
        registry.restore(target)

    def clear(self):
        """Discard all recorded snapshots."""
        self.history.clear()
