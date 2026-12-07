"""Snapshot stack supporting single-step rollback of state transitions."""

from parser import Err


class Entry:
    """One recorded command together with the state that preceded it."""

    def __init__(self, op, image_id, snapshot):
        self.op = op
        self.image_id = image_id
        self.snapshot = snapshot


class History:
    """Bounded undo stack; snapshots are full canvas clones or absence markers."""

    def __init__(self, limit=200):
        self.limit = limit
        self.entries = []

    def push(self, op, image_id, snapshot):
        self.entries.append(Entry(op, image_id, snapshot))
        if len(self.entries) > self.limit:
            self.entries = self.entries[len(self.entries) - self.limit:]

    def depth(self):
        return len(self.entries)

    def undo(self, store):
        """Restore the previous canvas state and return the reverted op name."""
        if not self.entries:
            raise Err("EMPTY_UNDO")
        entry = self.entries.pop()
        if entry.snapshot is None:
            store.discard(entry.image_id)
        else:
            store.restore(entry.snapshot)
        return entry.op
