"""Per-track undo journal for tempo edits."""


class JournalLog:
    """Stores the latest prior tempo for each edited bar."""

    def __init__(self):
        self.entries = {}

    def record(self, track_id, bar, old_value):
        """Push one reversible edit."""
        bucket = self.entries.setdefault(track_id, [])
        bucket.append((bar, old_value))

    def has_undo(self, track_id):
        """Return whether a track has a reversible edit."""
        return bool(self.entries.get(track_id))

    def pop(self, track_id):
        """Remove and return the newest reversible edit, if any."""
        bucket = self.entries.get(track_id)
        if not bucket:
            return None
        return bucket.pop()

    def clear(self, track_id):
        """Drop all history for a track."""
        self.entries.pop(track_id, None)
