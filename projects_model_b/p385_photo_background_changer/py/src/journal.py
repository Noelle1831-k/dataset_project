"""Per-photo snapshot history and rollback replay."""


class JournalLog:
    """Append-only version histories keyed by photo identity."""

    def __init__(self):
        self._history = {}

    def record(self, photo):
        """Store a detached snapshot at the entity's current version."""
        self._history.setdefault(photo.photo_id, []).append(photo.clone())
        return photo.version

    def depth(self, photo_id):
        return len(self._history.get(photo_id, []))

    def rewind(self, photo_id, steps):
        """Restore a prior snapshot, discarding newer versions."""
        history = self._history.get(photo_id)
        if history is None or steps < 1 or steps >= len(history):
            return None
        target_index = len(history) - 1 - steps
        snapshot = history[target_index].clone()
        self._history[photo_id] = history[:target_index + 1]
        return snapshot

    def clear(self, photo_id):
        self._history.pop(photo_id, None)
