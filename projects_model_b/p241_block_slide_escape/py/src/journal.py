"""Transaction journal with snapshot rollback support."""


class Journal:
    """Chronological action log; each entry owns a complete prior snapshot."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Discard all history after a fresh INIT."""
        self.entries = []

    def record(self, kind, score, board, registry):
        """Capture state before a mutation and attach action metadata."""
        entry = {
            "kind": kind,
            "score": int(score),
            "board": board.clone(),
            "registry": registry.snapshot(),
        }
        self.entries.append(entry)

    def size(self):
        """Number of undoable actions."""
        return len(self.entries)

    def total_points(self):
        """Sum of retained action awards."""
        total = 0
        for entry in self.entries:
            total += entry["score"]
        return total

    def point_values(self):
        """Copy of retained action awards for statistical rollups."""
        values = []
        for entry in self.entries:
            values.append(entry["score"])
        return values

    def rewind(self, count):
        """Remove up to count newest entries and return the oldest snapshot."""
        if not self.entries:
            return None
        actual = count
        if actual > len(self.entries):
            actual = len(self.entries)
        oldest = self.entries[-actual]
        del self.entries[-actual:]
        return (oldest, actual)
