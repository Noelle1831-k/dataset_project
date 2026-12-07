"""JOURNAL: mutation snapshots and deterministic reverse replay."""


class JournalLog:
    """Stores one snapshot entry for every successful mutation."""

    def __init__(self):
        self._entries = []

    def push(self, kind, record_id, old_record):
        self._entries.append({"kind": kind, "id": record_id,
                              "old": old_record})

    def depth(self):
        return len(self._entries)

    def rollback(self, registry, steps):
        """Revert up to `steps` entries, newest first, and report the count."""
        actual = 0
        while actual < steps and self._entries:
            entry = self._entries.pop()
            if entry["old"] is None:
                registry.discard(entry["id"])
            else:
                registry.put(entry["old"])
            actual += 1
        return actual
