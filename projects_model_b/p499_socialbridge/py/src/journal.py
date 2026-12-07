"""Transaction history snapshots and rewind support."""


class JournalLog:
    """A bounded-by-input history of complete pre-mutation snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot, label):
        self.entries.append({"label": label, "snapshot": snapshot})

    def size(self):
        return len(self.entries)

    def can_rewind(self, steps):
        """A rewind is legal only inside the currently recorded history."""
        return steps > 0 and steps <= len(self.entries)

    def rewind(self, steps):
        target = len(self.entries) - steps
        snapshot = self.entries[target]["snapshot"]
        self.entries = self.entries[:target]
        return snapshot

    def last_label(self):
        if not self.entries:
            return "none"
        return self.entries[-1]["label"]

    def labels(self):
        return [entry["label"] for entry in self.entries]
