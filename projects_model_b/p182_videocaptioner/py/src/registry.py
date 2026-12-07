"""Indexed track repository and aggregate counters."""

from domain import MAX_CUES_PER_TRACK, MAX_TOTAL_CUES, MAX_TRACKS, make_track
from lexer import InputError


class Registry:
    """Owns tracks, their cue indexes, and global mutation counters."""

    def __init__(self):
        self.tracks = {}
        self.sequence = 0
        self.total_cues = 0

    def find(self, track_id):
        """Return a track or raise the public NOTFOUND code."""
        track = self.tracks.get(track_id)
        if track is None:
            raise InputError("NOTFOUND")
        return track

    def add_track(self, track_id, lang, duration_ms):
        """Insert a new track and advance the registration sequence."""
        if track_id in self.tracks:
            raise InputError("DUP")
        if len(self.tracks) >= MAX_TRACKS:
            raise InputError("LIMIT")
        self.sequence += 1
        track = make_track(track_id, lang, duration_ms, self.sequence)
        self.tracks[track_id] = track
        return track

    def add_cue(self, track_id, cue):
        """Insert one cue after enforcing capacity and start uniqueness."""
        track = self.find(track_id)
        if cue.start_ms in track.cues:
            raise InputError("DUP")
        if track.cue_count() >= MAX_CUES_PER_TRACK or self.total_cues >= MAX_TOTAL_CUES:
            raise InputError("LIMIT")
        track.cues[cue.start_ms] = cue
        self.total_cues += 1
        return track

    def put_cue(self, track, cue):
        """Replace an existing cue without changing aggregate counts."""
        track.cues[cue.start_ms] = cue

    def remove_cue(self, track_id, start_ms):
        """Delete a start-keyed cue and return its last value."""
        track = self.find(track_id)
        cue = track.cues.pop(start_ms, None)
        if cue is None:
            raise InputError("NOTFOUND")
        self.total_cues -= 1
        return track, cue

    def restore_cue(self, track_id, cue):
        """Reinsert a journaled cue when replaying a rollback."""
        track = self.find(track_id)
        track.cues[cue.start_ms] = cue
        self.total_cues += 1

    def remove_track(self, track_id):
        """Remove a registration and any cues still attached to it."""
        track = self.tracks.pop(track_id, None)
        if track is None:
            raise InputError("NOTFOUND")
        self.total_cues -= len(track.cues)
        return track

    def all_tracks(self):
        """Return tracks in lexicographic id order."""
        return [self.tracks[key] for key in sorted(self.tracks)]

    def all_cues(self):
        """Return (track, cue) pairs sorted by track id and start."""
        pairs = []
        for track in self.all_tracks():
            for start in sorted(track.cues):
                pairs.append((track, track.cues[start]))
        return pairs
