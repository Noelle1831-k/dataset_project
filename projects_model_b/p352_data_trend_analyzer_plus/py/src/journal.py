"""Mutation journal with deterministic LIFO rollback replay."""


class JournalLog:
    """Stores compact inverse records instead of whole registry snapshots."""

    def __init__(self):
        self._entries = []

    def __len__(self):
        return len(self._entries)

    def record_register(self, series_id):
        self._entries.append(("register", series_id, -1, 0))

    def record_ingest(self, series_id):
        self._entries.append(("ingest", series_id, -1, 0))

    def record_revise(self, series_id, index, old_value):
        self._entries.append(("revise", series_id, index, old_value))

    def undo(self, registry, steps):
        """Reverse the newest records, returning the count actually undone."""
        undone = 0
        while undone < steps and self._entries:
            kind, series_id, index, old_value = self._entries.pop()
            series = registry.find(series_id)
            if kind == "register":
                registry.remove(series_id)
            elif kind == "ingest" and series is not None and series.values:
                series.values.pop()
            elif kind == "revise" and series is not None:
                if 0 <= index < len(series.values):
                    series.values[index] = old_value
            undone += 1
        return undone
