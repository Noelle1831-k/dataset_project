"""Indexed entity repository with live counts and aggregate counters."""
from domain import CAPACITY


class Registry:
    """Dict-backed track store keyed by identifier, ordered on demand."""

    def __init__(self):
        self.tracks = {}
        self.registered_total = 0
        self.removed_total = 0
        self.rollback_total = 0

    def live_count(self):
        """Number of currently registered tracks."""
        return len(self.tracks)

    def has(self, ident):
        """Membership probe used by operations before mutation."""
        return ident in self.tracks

    def get(self, ident):
        """Return the live track or None."""
        return self.tracks.get(ident)

    def add(self, track):
        """Insert a new track; returns OK, DUP or LIMIT."""
        if track.ident in self.tracks:
            return "DUP"
        if len(self.tracks) >= CAPACITY:
            return "LIMIT"
        self.tracks[track.ident] = track
        self.registered_total += 1
        return "OK"

    def put(self, track):
        """Restore a snapshot without touching registration counters."""
        self.tracks[track.ident] = track

    def remove(self, ident):
        """Delete a track; returns the removed entity or None."""
        track = self.tracks.pop(ident, None)
        if track is not None:
            self.removed_total += 1
        return track

    def sorted_tracks(self):
        """All live tracks ordered by identifier ascending."""
        return [self.tracks[key] for key in sorted(self.tracks.keys())]

    def keys_sorted(self):
        """Sorted identifier list for deterministic scans."""
        return sorted(self.tracks.keys())

    def aggregate(self, bucket_field):
        """Group live tracks by descriptor or key, returning name -> tracks."""
        groups = {}
        for track in self.sorted_tracks():
            name = track.ident and getattr(track, bucket_field)
            groups.setdefault(name, []).append(track)
        return groups

    def stats(self):
        """Audit counters exposed for the router's summary path."""
        return (self.registered_total, self.removed_total, self.rollback_total)
