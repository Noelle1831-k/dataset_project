"""Snapshot journal powering exact multi-step rollback."""
MAX_ENTRIES = 512


class JournalLog:
    """A bounded stack of pre-mutation ledger snapshots."""

    def __init__(self):
        self.entries = []
        self.total_records = 0

    def record(self, label, snapshot):
        """Record the state that existed before a successful mutation."""
        if len(self.entries) >= MAX_ENTRIES:
            self.entries.pop(0)
        self.entries.append({"label": label, "snapshot": snapshot})
        self.total_records += 1

    def depth(self):
        """Number of mutations currently available for undo."""
        return len(self.entries)

    def undo(self, steps):
        """Restore the state preceding the newest `steps` mutations."""
        if steps < 1 or steps > len(self.entries):
            return None
        index = len(self.entries) - steps
        entry = self.entries[index]
        del self.entries[index:]
        return entry

    def last_label(self):
        """Label of the newest undoable mutation, or empty."""
        if not self.entries:
            return ""
        return self.entries[-1]["label"]
