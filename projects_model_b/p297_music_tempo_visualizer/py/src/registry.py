"""Indexed repository of tempo tracks."""


class Registry:
    """Keeps creation order alongside constant-time id lookup."""

    def __init__(self):
        self.tracks = {}
        self.order = []

    def add(self, track):
        """Insert a track; return false when the id already exists."""
        if track.track_id in self.tracks:
            return False
        self.tracks[track.track_id] = track
        self.order.append(track.track_id)
        return True

    def get(self, track_id):
        """Look up a track or return None."""
        return self.tracks.get(track_id)

    def has(self, track_id):
        """Return whether an id is registered."""
        return track_id in self.tracks

    def all_tracks(self):
        """Return tracks in stable creation order."""
        return [self.tracks[track_id] for track_id in self.order]

    def count(self):
        """Return the number of registered tracks."""
        return len(self.tracks)
