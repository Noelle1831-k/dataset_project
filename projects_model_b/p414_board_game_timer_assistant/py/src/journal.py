"""Append-only transaction journal with snapshot replay support."""


class JournalLog:
    """Stores the pre-image of every successful mutating command."""

    def __init__(self):
        self.entries = []

    def record(self, op, ident, before):
        """Append one pre-image and return the new journal depth."""
        self.entries.append({"op": op, "ident": ident, "before": before})
        return len(self.entries)

    def size(self):
        return len(self.entries)

    def take(self, count):
        """Detach the last count entries, or None when out of range."""
        if count <= 0 or count > len(self.entries):
            return None
        batch = self.entries[-count:]
        del self.entries[-count:]
        return batch

    def ops(self):
        """Return the operation labels currently retained."""
        return [entry["op"] for entry in self.entries]

    def clear(self):
        """Drop all retained history."""
        self.entries = []
