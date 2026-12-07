"""Per-photo transaction history and rollback replay."""


class JournalLog:
    """A stack of pre-edit snapshots keyed by photo identifier."""

    def __init__(self):
        self.histories = {}
        self.push_total = 0
        self.pop_total = 0

    def push(self, photo_id, snapshot):
        """Record the state that precedes the next edit."""
        if photo_id not in self.histories:
            self.histories[photo_id] = []
        self.histories[photo_id].append(snapshot)
        self.push_total += 1

    def pop(self, photo_id):
        """Return the latest snapshot, or None when history is empty."""
        stack = self.histories.get(photo_id)
        if not stack:
            return None
        snapshot = stack.pop()
        self.pop_total += 1
        return snapshot

    def depth(self, photo_id):
        """Return the number of undoable edits for one photo."""
        return len(self.histories.get(photo_id, []))

    def total_depth(self):
        """Return all undoable edits across the collection."""
        return sum(len(stack) for stack in self.histories.values())

    def has_history(self, photo_id):
        """Return whether a rollback can be served."""
        return self.depth(photo_id) > 0

    def discard(self, photo_id):
        """Clear a photo's history when its record is replaced."""
        if photo_id in self.histories:
            del self.histories[photo_id]
        return True

    def summary(self):
        """Return compact counters used by the report command."""
        return {
            "pushes": self.push_total,
            "pops": self.pop_total,
            "depth": self.total_depth(),
        }
