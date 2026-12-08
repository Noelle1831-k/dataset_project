"""LIFO transaction journal holding pre-mutation repository snapshots."""

import lexer


class JournalLog:
    """A bounded-by-flow stack of lightweight state snapshots."""

    def __init__(self):
        self._entries = []

    def record(self, label, snapshot):
        """Push a pre-change snapshot with a diagnostic label."""
        self._entries.append((label, snapshot))

    def empty(self):
        """True when no mutations are available to undo."""
        return len(self._entries) == 0

    def size(self):
        """Return the number of retained history entries."""
        return len(self._entries)

    def labels(self):
        """Return recorded labels in chronological order."""
        return [entry[0] for entry in self._entries]

    def rollback(self, steps, restore):
        """Pop up to steps snapshots and invoke restore for each."""
        if steps < 0:
            raise lexer.TokenError("ERR RANGE")
        applied = 0
        while applied < steps and self._entries:
            _label, snapshot = self._entries.pop()
            restore(snapshot)
            applied += 1
        return applied
