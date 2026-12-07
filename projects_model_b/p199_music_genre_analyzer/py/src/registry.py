"""Indexed track repository and aggregate counters."""


class Registry:
    """Dictionary-backed store preserving deterministic sorted iteration."""

    def __init__(self):
        self._tracks = {}
        self._operations = 0

    def add(self, track):
        """Insert a new track; duplicate ids are rejected."""
        if track.ident in self._tracks:
            return False
        self._tracks[track.ident] = track
        self._operations += 1
        return True

    def get(self, ident):
        """Look up a track by id."""
        return self._tracks.get(ident)

    def remove(self, ident):
        """Remove and return a track, or None when absent."""
        track = self._tracks.pop(ident, None)
        if track is not None:
            self._operations += 1
        return track

    def replace(self, track):
        """Restore an existing id after validation."""
        if track.ident not in self._tracks:
            return False
        self._tracks[track.ident] = track
        self._operations += 1
        return True

    def put_back(self, track):
        """Restore a removed track without incrementing the counter."""
        self._tracks[track.ident] = track

    def tracks(self):
        """All tracks in id order."""
        return [self._tracks[key] for key in sorted(self._tracks)]

    def count(self):
        """Current number of registered tracks."""
        return len(self._tracks)

    def operations(self):
        """Count successful mutations for diagnostics."""
        return self._operations
