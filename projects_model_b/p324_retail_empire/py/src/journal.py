"""Successful mutation journal with snapshots for deterministic undo."""
import copy


class JournalLog:
    """Append-only command history with bounded rollback."""

    def __init__(self):
        self.entries = []
        self.snapshots = []

    def append(self, parsed):
        """Record one normalized successful mutation."""
        self.entries.append((parsed.cmd, list(parsed.args)))

    def capture(self, reg):
        """Store a deep state snapshot aligned with the newest mutation."""
        self.snapshots.append(copy.deepcopy(reg.stores))

    def size(self):
        """Current number of replayable mutations."""
        return len(self.entries)

    def rollback(self, count):
        """Drop the newest count records and return the retained list."""
        if count < 1 or count > len(self.entries):
            return None
        keep = len(self.entries) - count
        del self.entries[keep:]
        del self.snapshots[keep:]
        return list(self.entries)

    def restore(self, reg):
        """Restore the newest retained snapshot, or an empty registry."""
        if not self.snapshots:
            reg.reset()
        else:
            reg.stores = copy.deepcopy(self.snapshots[-1])

    def clear(self):
        """Clear history before rebuilding from retained records."""
        self.entries = []
