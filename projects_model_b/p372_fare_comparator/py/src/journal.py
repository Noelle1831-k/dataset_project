"""Compact undo journal with state deltas rather than full snapshots."""


class JournalLog:
    """Records only the information needed to reverse each mutation."""

    def __init__(self):
        self.entries = []

    def record_provider(self, index):
        """Remember the position of an appended provider."""
        self.entries.append({"kind": "provider", "index": index})

    def record_discount(self, index, old_discount):
        """Remember a provider's previous promotion value."""
        self.entries.append({"kind": "discount", "index": index, "old": old_discount})

    def record_quotes(self, old_count):
        """Remember the quote length before a batch append."""
        self.entries.append({"kind": "quotes", "old_count": old_count})

    def pop(self):
        """Remove and return the newest journal entry."""
        if not self.entries:
            return None
        return self.entries.pop()

    def count(self):
        """Return the number of reversible mutations."""
        return len(self.entries)
