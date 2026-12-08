"""Indexed repository for active waveform tracks."""


class Repository:
    """A tiny ordered registry with immutable snapshot support."""

    def __init__(self):
        self._tracks = {}
        self.revision = 0

    def add(self, track):
        """Insert a track, returning False when its ID is already present."""
        if track.track_id in self._tracks:
            return False
        self._tracks[track.track_id] = track
        self.revision += 1
        return True

    def put(self, track):
        """Replace an existing track or insert a new one."""
        self._tracks[track.track_id] = track
        self.revision += 1
        return True

    def get(self, track_id):
        """Look up a track by ID, or None."""
        return self._tracks.get(track_id)

    def remove(self, track_id):
        """Delete a present track and report whether it existed."""
        if track_id not in self._tracks:
            return False
        del self._tracks[track_id]
        self.revision += 1
        return True

    def count(self):
        """Aggregate counter exposed by the registry."""
        return len(self._tracks)

    def ids(self):
        """Return every active ID in deterministic lexical order."""
        return sorted(self._tracks)

    def all_tracks(self):
        """Return active tracks sorted by ID."""
        return [self._tracks[key] for key in self.ids()]

    def snapshot(self):
        """Capture a cheap immutable mapping of the current registry."""
        return dict(self._tracks)

    def restore(self, snapshot):
        """Replace all state with a previously captured mapping."""
        self._tracks = dict(snapshot)
        self.revision += 1
