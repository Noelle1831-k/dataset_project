"""Indexed in-memory repository for registered musical tracks."""

from lexer import CliError
from domain import build_track, check_track


class TrackRegistry:
    """Store tracks by primary key and maintain aggregate counters."""

    def __init__(self):
        self.tracks = {}
        self.revision = 0
        self.total_notes = 0

    def contains(self, track_id):
        return track_id in self.tracks

    def get(self, track_id):
        return self.tracks.get(track_id)

    def require(self, track_id):
        track = self.tracks.get(track_id)
        if track is None:
            raise CliError("NOT_FOUND", "id=" + track_id)
        return track

    def add(self, track):
        if track.track_id in self.tracks:
            raise CliError("CONFLICT", "id=" + track.track_id)
        self.tracks[track.track_id] = check_track(track)
        self.total_notes += len(track.notes)

    def replace(self, track):
        """Restore or overwrite an entity while keeping aggregates exact."""
        old = self.tracks.get(track.track_id)
        if old is not None:
            self.total_notes -= len(old.notes)
        self.tracks[track.track_id] = check_track(track)
        self.total_notes += len(track.notes)

    def drop(self, track_id):
        old = self.tracks.pop(track_id, None)
        if old is not None:
            self.total_notes -= len(old.notes)

    def update_notes(self, track_id, notes):
        track = self.require(track_id)
        self.total_notes += len(notes) - len(track.notes)
        track.notes = list(notes)
        track.analyzed = False
        track.tonic = -1
        track.mode = ""
        track.confidence = 0
        track.signature = 0

    def bump_revision(self):
        self.revision += 1
        return self.revision

    def active_ids(self):
        return sorted(self.tracks)

    def all_tracks(self):
        return [self.tracks[key] for key in sorted(self.tracks)]

    def count(self):
        return len(self.tracks)

    def note_total(self):
        return self.total_notes
