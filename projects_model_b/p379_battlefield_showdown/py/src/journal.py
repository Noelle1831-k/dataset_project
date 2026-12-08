"""Transactional history, snapshots and bounded rollback replay."""


class JournalLog:
    """A stack of pre-mutation snapshots used for exact undo."""

    def __init__(self, cap=64):
        self.entries = []
        self.cap = cap

    def capture(self, registry, label):
        """Record the current live state before a mutation."""
        self.entries.append({
            "label": label,
            "state": registry.export_state(),
        })
        if len(self.entries) > self.cap:
            self.entries.pop(0)

    def count(self):
        """Expose the number of replayable mutations."""
        return len(self.entries)

    def latest_label(self):
        """Return the most recent transaction label or a sentinel."""
        if not self.entries:
            return "-"
        return self.entries[-1]["label"]

    def replay(self, steps):
        """Pop steps entries and return the state preceding the oldest one."""
        if steps < 1 or steps > len(self.entries):
            return None
        index = len(self.entries) - steps
        snapshot = self.entries[index]["state"]
        self.entries = self.entries[:index]
        return snapshot

    def clear(self):
        """Discard all replay history."""
        self.entries = []
