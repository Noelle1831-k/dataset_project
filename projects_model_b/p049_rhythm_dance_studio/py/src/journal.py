"""Bounded mutation journal: snapshot recording and rollback replay."""
MAX_DEPTH = 256


class JournalLog:
    """Ring of post-mutation snapshots; oldest snapshots are discarded."""

    def __init__(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def push(self, snap):
        """Record the state that follows one accepted mutation."""
        self.records.append(snap)
        overflow = len(self.records) - MAX_DEPTH
        while overflow > 0:
            self.records.pop(0)
            overflow -= 1

    def rewind(self, steps):
        """Undo `steps` mutations; return (ok, snapshot_to_restore)."""
        if not self.records:
            return (False, None)
        if steps < 1:
            return (False, None)
        if steps > len(self.records):
            return (False, None)
        keep = len(self.records) - steps
        snap = self.records[keep - 1] if keep > 0 else {}
        del self.records[keep:]
        return (True, snap)
