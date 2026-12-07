"""Snapshot journal and consume-only rollback history."""

MAX_JOURNAL = 10_000


class JournalLog:
    """Stores one whole-registry snapshot before each successful mutation."""

    def __init__(self):
        self._entries = []

    def __len__(self):
        return len(self._entries)

    def record(self, snapshot):
        """Append a pre-mutation snapshot, keeping a bounded history."""
        if len(self._entries) >= MAX_JOURNAL:
            del self._entries[0]
        self._entries.append(snapshot)

    def rewind(self, requested):
        """Consume up to requested snapshots; return (applied, target state)."""
        applied = min(requested, len(self._entries))
        if applied == 0:
            return 0, None
        target = len(self._entries) - applied
        snapshot = self._entries[target]
        del self._entries[target:]
        return applied, snapshot

    def size(self):
        return len(self._entries)

    def clear(self):
        self._entries = []
