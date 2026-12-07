"""Append-only transaction journal with bounded capacity and replay support."""
JOURNAL_CAP = 512
ENTRY_KINDS = ("REGISTER", "UPDATE", "REMOVE")


class JournalLog:
    """Ordered log of state transitions; newest entry is rolled back first."""

    def __init__(self, capacity=JOURNAL_CAP):
        self.entries = []
        self.capacity = capacity
        self.dropped = 0

    def size(self):
        """Current number of replayable entries."""
        return len(self.entries)

    def is_empty(self):
        """True when no transaction can be rolled back."""
        return len(self.entries) == 0

    def push(self, kind, ident, snapshot):
        """Record one transition, evicting the oldest entry at capacity."""
        if kind not in ENTRY_KINDS:
            raise ValueError("bad journal kind")
        entry = {"kind": kind, "id": ident, "snapshot": snapshot}
        self.entries.append(entry)
        while len(self.entries) > self.capacity:
            self.entries.pop(0)
            self.dropped += 1
        return entry

    def pop(self):
        """Remove and return the newest entry, or None when exhausted."""
        if len(self.entries) == 0:
            return None
        return self.entries.pop()

    def peek(self):
        """Inspect the newest entry without consuming it."""
        if len(self.entries) == 0:
            return None
        return self.entries[-1]

    def kinds(self):
        """Sorted multiset of entry kinds, used by diagnostics."""
        labels = {}
        for entry in self.entries:
            labels[entry["kind"]] = labels.get(entry["kind"], 0) + 1
        return labels
