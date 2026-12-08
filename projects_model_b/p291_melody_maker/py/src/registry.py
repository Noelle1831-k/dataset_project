"""Indexed track repository and aggregate counters."""
from domain import track_beats


class Registry:
    """Identifier-keyed collection with deterministic iteration."""

    def __init__(self):
        self._tracks = {}

    def create(self, track):
        self._tracks[track.ident] = track
        return track

    def get(self, ident):
        return self._tracks.get(ident)

    def replace(self, track):
        self._tracks[track.ident] = track

    def exists(self, ident):
        return ident in self._tracks

    def size(self):
        return len(self._tracks)

    def ordered(self):
        """Return every track in ascending id order."""
        return [self._tracks[key] for key in sorted(self._tracks)]

    def note_total(self):
        total = 0
        for track in self._tracks.values():
            total += len(track.notes)
        return total

    def beat_total(self):
        total = 0
        for track in self._tracks.values():
            total += track_beats(track)
        return total

    def style_counts(self):
        counts = {}
        for track in self._tracks.values():
            counts[track.style] = counts.get(track.style, 0) + 1
        return counts
