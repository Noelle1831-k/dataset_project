"""Indexed repository for active tracks and its aggregate counters."""


class Repository:
    """Small in-memory track index keyed by identifier."""

    def __init__(self):
        self._tracks = {}

    def contains(self, track_id):
        return track_id in self._tracks

    def get(self, track_id):
        return self._tracks.get(track_id)

    def put(self, track):
        self._tracks[track.track_id] = track

    def remove(self, track_id):
        return self._tracks.pop(track_id, None)

    def count(self):
        return len(self._tracks)

    def all_tracks(self):
        return list(self._tracks.values())

    def export_state(self):
        """Capture immutable track references for journaling."""
        return list(self._tracks.values())

    def restore_state(self, tracks):
        """Replace the index with a previously captured state."""
        self._tracks = {track.track_id: track for track in tracks}
