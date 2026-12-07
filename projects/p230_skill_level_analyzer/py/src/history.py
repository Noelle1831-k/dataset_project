"""Bounded last-in-first-out undo journal for catalog mutations."""

from store import MAX_HISTORY


class History:
    """Stores compact inverse actions rather than whole-store snapshots."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Discard all recorded actions."""
        self.entries = []

    def is_empty(self):
        """Tell callers whether UNDO has anything to replay."""
        return len(self.entries) == 0

    def is_full(self):
        """Capacity guard used before a state transition begins."""
        return len(self.entries) >= MAX_HISTORY

    def depth(self):
        """Expose the current journal size for diagnostics."""
        return len(self.entries)

    def record_add(self, skill):
        """An inverse of ADD is removal of the same id."""
        if self.is_full():
            return False
        self.entries.append(("ADD", skill))
        return True

    def record_update(self, old_skill):
        """An inverse of UPDATE restores the complete previous snapshot."""
        if self.is_full():
            return False
        self.entries.append(("UPDATE", old_skill))
        return True

    def record_delete(self, old_skill):
        """An inverse of DEL reinserts the removed record."""
        if self.is_full():
            return False
        self.entries.append(("DEL", old_skill))
        return True

    def undo(self, store):
        """Replay exactly one inverse action and return its kind and id."""
        if self.is_empty():
            return None
        kind, snapshot = self.entries.pop()
        if kind == "ADD":
            store.remove(snapshot.skill_id)
        elif kind == "UPDATE":
            store.replace(snapshot)
        else:
            store.insert(snapshot)
        return kind, snapshot.skill_id
