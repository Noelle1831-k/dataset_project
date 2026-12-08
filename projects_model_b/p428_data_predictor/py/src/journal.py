"""Snapshot journal backing the UNDO command."""

import domain

MAX_ENTRIES = 64


class JournalLog:
    """Stack of pre-mutation copies, newest last, keyed by dataset id."""

    def __init__(self):
        self.entries = []
        self.replays = 0

    def push(self, ident, action, dataset):
        """Record a deep snapshot before a state changing operation."""
        self.entries.append({
            "ident": ident,
            "action": action,
            "snapshot": dataset.clone(),
            "rows": len(dataset.rows),
        })
        if len(self.entries) > MAX_ENTRIES:
            del self.entries[0]

    def pop(self, ident):
        """Remove and return the newest snapshot for one dataset."""
        for pos in range(len(self.entries) - 1, -1, -1):
            entry = self.entries[pos]
            if entry["ident"] == ident:
                del self.entries[pos]
                self.replays += 1
                return entry
        return None

    def depth(self, ident):
        """Count pending snapshots for one dataset."""
        return sum(1 for entry in self.entries if entry["ident"] == ident)

    def total(self):
        """Total pending snapshots across all datasets."""
        return len(self.entries)

    def latest_action(self, ident):
        """Name of the newest pending action, or None."""
        for entry in reversed(self.entries):
            if entry["ident"] == ident:
                return entry["action"]
        return None

    def clear(self):
        """Drop the whole history (used on reset paths)."""
        self.entries = []
