"""Append-only mutation journal with reverse-replay rollback support."""

JOURNAL_CAP = 64


class JournalLog:
    """Records committed mutations as reversible entries."""

    def __init__(self, cap=JOURNAL_CAP):
        self.entries = []
        self.cap = cap
        self.total_commits = 0

    def record_register(self, article):
        """Entry describing a creation: rollback deletes the id."""
        self._push({"kind": "reg", "hid": article.hid})

    def record_update(self, article, before):
        """Entry describing an update: rollback restores the prior snapshot."""
        self._push({"kind": "upd", "hid": article.hid, "before": before})

    def record_remove(self, article):
        """Entry describing a removal: rollback re-inserts the entity."""
        self._push({"kind": "rem", "hid": article.hid, "snap": article.snapshot()})

    def _push(self, entry):
        """Commit an entry, trimming the oldest when at capacity."""
        self.entries.append(entry)
        self.total_commits += 1
        if len(self.entries) > self.cap:
            self.entries.pop(0)

    def depth(self):
        """Number of reversible entries currently available."""
        return len(self.entries)

    def is_empty(self):
        """Guard used by ROLLBACK range validation."""
        return len(self.entries) == 0

    def peek(self):
        """Most recent entry without consuming it."""
        if not self.entries:
            return None
        return self.entries[-1]

    def pop(self):
        """Consume the most recent entry for reverse replay."""
        if not self.entries:
            return None
        return self.entries.pop()

    def clear(self):
        """Drop all entries (used after a full replay)."""
        self.entries = []

    def replay_hint(self, n):
        """Validate the requested replay count against current depth."""
        if n < 1 or n > self.cap:
            return "BAD_ARG"
        if n > self.depth():
            return "EMPTY_JOURNAL"
        return None
