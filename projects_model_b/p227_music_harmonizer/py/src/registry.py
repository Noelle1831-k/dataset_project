"""Indexed repository for tracks and aggregate iteration helpers."""

from domain import Track


class Registry:
    """Owns the live track map and exposes deterministic snapshots."""

    def __init__(self):
        self.tracks = {}

    def count(self):
        return len(self.tracks)

    def exists(self, track_id):
        return track_id in self.tracks

    def add(self, track):
        """Insert a track after the caller has checked for duplicate ids."""
        self.tracks[track.track_id] = track

    def get(self, track_id):
        return self.tracks.get(track_id)

    def remove(self, track_id):
        return self.tracks.pop(track_id, None)

    def all_tracks(self):
        """Return tracks in ascending id order, independent of insertion order."""
        return [self.tracks[key] for key in sorted(self.tracks)]

    def snapshot(self):
        """Clone every entity so journal history cannot alias live state."""
        return {key: track.clone() for key, track in self.tracks.items()}

    def restore(self, snapshot):
        """Replace live state with an independently cloned snapshot map."""
        self.tracks = {key: track.clone() for key, track in snapshot.items()}

    def aggregate(self):
        """Collect counters used by global reports and metrics rollups."""
        totals = {
            "tracks": 0, "notes": 0, "harmony": 0, "tension": 0,
            "score": 0, "total_interval": 0,
            "min_note": 127, "max_note": 0,
        }
        for track in self.tracks.values():
            totals["tracks"] += 1
            totals["notes"] += len(track.notes)
            totals["harmony"] += len(track.harmony)
            totals["tension"] += track.tension
            totals["score"] += track.score
            totals["total_interval"] += track.total_interval
            if track.harmony:
                totals["min_note"] = min(totals["min_note"], min(track.harmony))
                totals["max_note"] = max(totals["max_note"], max(track.harmony))
        return totals
