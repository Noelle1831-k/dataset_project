"""Indexed track repository with per-instrument aggregate counters."""


class Registry:
    """Insertion-ordered map of track id -> Track plus instrument tallies."""

    def __init__(self):
        self._tracks = {}
        self._counts = {}

    def size(self):
        """Number of live tracks."""
        return len(self._tracks)

    def is_empty(self):
        """True when no track has been registered."""
        return not self._tracks

    def has(self, tid):
        """Membership test used by REGISTER duplicate detection."""
        return tid in self._tracks

    def get(self, tid):
        """Lookup helper returning the Track or None."""
        return self._tracks.get(tid)

    def _bump(self, instrument, delta):
        self._counts[instrument] = self._counts.get(instrument, 0) + delta

    def insert(self, track):
        """Store a new track and count its instrument."""
        self._tracks[track.tid] = track
        self._bump(track.instrument, 1)

    def remove(self, tid):
        """Drop a track, decrementing its instrument counter."""
        track = self._tracks.pop(tid)
        self._bump(track.instrument, -1)
        return track

    def all_tracks(self):
        """Live tracks in insertion order, as a list."""
        return list(self._tracks.values())

    def distinct_instruments(self):
        """Count of instruments that currently have at least one track."""
        return len([name for name, count in self._counts.items() if count > 0])

    def snapshot(self):
        """Plain dict of live tracks, cloned by the journal before storage."""
        state = {}
        for tid, track in self._tracks.items():
            state[tid] = track
        return state

    def restore(self, state):
        """Replace all contents with a journal snapshot and rebuild counters."""
        self._tracks = {}
        self._counts = {}
        for tid, track in state.items():
            self._tracks[tid] = track.clone()
            self._bump(track.instrument, 1)
