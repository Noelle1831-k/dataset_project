"""Indexed repository with aggregate lifecycle counters."""
from domain import Track


class Registry:
    """Insertion-independent track index keyed by identifier."""
    def __init__(self):
        self._items = {}
        self.created = 0
        self.removed = 0

    def add(self, track):
        """Add a fresh track and count the creation."""
        if track.track_id in self._items:
            raise ValueError("duplicate track")
        self._items[track.track_id] = track
        self.created += 1

    def put(self, track):
        """Replace an existing track without changing counters."""
        self._items[track.track_id] = track

    def exists(self, track_id):
        """Report whether an identifier is currently indexed."""
        return track_id in self._items

    def get(self, track_id):
        """Return the indexed entity or None."""
        return self._items.get(track_id)

    def remove(self, track_id):
        """Delete an indexed entity and count the removal."""
        if track_id not in self._items:
            return None
        track = self._items.pop(track_id)
        self.removed += 1
        return track

    def count(self):
        """Return the number of live tracks."""
        return len(self._items)

    def tracks(self):
        """Return live tracks in ascending identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture an independent full-state dictionary."""
        return {
            "tracks": {key: self._items[key].as_dict() for key in self._items},
            "created": self.created,
            "removed": self.removed,
        }

    def restore(self, snapshot):
        """Replay a previous snapshot into the live index and counters."""
        self._items = {
            key: Track.from_dict(value) for key, value in snapshot["tracks"].items()
        }
        self.created = snapshot["created"]
        self.removed = snapshot["removed"]
