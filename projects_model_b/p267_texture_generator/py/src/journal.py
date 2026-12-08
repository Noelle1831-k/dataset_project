"""Transaction history log holding registry snapshots for replay."""


class JournalLog:
    """LIFO stack of `(label, snapshot)` entries pushed before each mutation."""

    def __init__(self):
        self._entries = []
        self._labels = []

    def depth(self):
        return len(self._entries)

    def push(self, label, snapshot):
        """Record the pre-mutation state of the registry."""
        self._entries.append(snapshot)
        self._labels.append(label)
        return self.depth()

    def rollback(self, steps):
        """Pop `steps` entries and return the oldest popped snapshot."""
        if steps < 1 or steps > len(self._entries):
            return None
        snapshot = None
        for _ in range(steps):
            snapshot = self._entries.pop()
            self._labels.pop()
        return snapshot

    def labels(self):
        return list(self._labels)

    def recent(self, limit):
        """Last `limit` transaction labels, newest first."""
        if limit < 1:
            return []
        return list(reversed(self._labels[-limit:]))

    def summary(self):
        """Compact textual digest of the recorded transaction trail."""
        parts = []
        for label in self._labels[-6:]:
            parts.append(label)
        return " ".join(parts) if parts else "EMPTY"
