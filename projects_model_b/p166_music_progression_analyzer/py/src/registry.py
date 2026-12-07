"""Indexed in-memory repository for validated progression tracks."""

from lexer import EngineError


class Registry:
    """Versioned id-indexed collection with cheap immutable snapshots."""

    def __init__(self):
        self.tracks = {}
        self.version = 0

    def find(self, ident):
        """Return a track or None."""
        return self.tracks.get(ident)

    def insert(self, track):
        """Insert a new track after duplicate checking."""
        if track.ident in self.tracks:
            raise EngineError("DUPLICATE_ID")
        self.tracks[track.ident] = track

    def replace(self, track):
        """Replace an existing track by identifier."""
        if track.ident not in self.tracks:
            raise EngineError("NOT_FOUND")
        self.tracks[track.ident] = track

    def remove(self, ident):
        """Remove a track and return it."""
        if ident not in self.tracks:
            raise EngineError("NOT_FOUND")
        return self.tracks.pop(ident)

    def count(self):
        """Number of live tracks."""
        return len(self.tracks)

    def values(self):
        """Tracks in identifier order."""
        return [self.tracks[key] for key in sorted(self.tracks)]

    def snapshot(self):
        """Capture the state before a mutation."""
        return self.version, dict(self.tracks)

    def restore(self, state):
        """Restore a previously captured snapshot."""
        version, tracks = state
        self.version = version
        self.tracks = dict(tracks)

    def counters(self):
        """Mode totals used by aggregate reporting."""
        major = 0
        minor = 0
        for track in self.tracks.values():
            if track.mode == "major":
                major += 1
            else:
                minor += 1
        return major, minor
