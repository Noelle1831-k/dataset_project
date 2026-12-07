"""Indexed repository for animation tracks and their keyframes."""

from domain import Keyframe, MAX_TRACKS, Track


class Repository:
    """Owns tracks plus aggregate counters used by reports."""

    def __init__(self):
        self.tracks = {}

    def count(self):
        """Return the number of registered tracks."""
        return len(self.tracks)

    def key_count(self):
        """Return the total number of stored keyframes."""
        total = 0
        for track in self.tracks.values():
            total += len(track.keys)
        return total

    def find(self, name):
        """Look up a track by canonical name, or None."""
        return self.tracks.get(name)

    def add(self, track):
        """Insert a fully validated track."""
        if track.name in self.tracks or len(self.tracks) >= MAX_TRACKS:
            return False
        self.tracks[track.name] = track
        track.sort_keys()
        return True

    def add_key(self, track, key):
        """Insert a unique frame into a track."""
        if track.find(key.frame) is not None:
            return False
        track.keys.append(key)
        track.sort_keys()
        return True

    def remove_key(self, track, frame):
        """Remove a frame, returning whether it existed."""
        key = track.find(frame)
        if key is None:
            return False
        track.keys.remove(key)
        return True

    def ordered(self):
        """Yield tracks in canonical name order."""
        for name in sorted(self.tracks):
            yield self.tracks[name]

    def snapshot(self):
        """Capture a detached copy of every track for journal replay."""
        snap = []
        for track in self.ordered():
            snap.append({
                "name": track.name,
                "fps": track.fps,
                "duration": track.duration,
                "keys": [Keyframe(k.frame, k.value, k.easing) for k in track.keys],
            })
        return snap

    def restore(self, snap):
        """Replace current state with a journal snapshot."""
        self.tracks = {}
        for item in snap:
            track = Track(item["name"], item["fps"], item["duration"])
            track.keys = [Keyframe(k.frame, k.value, k.easing) for k in item["keys"]]
            self.tracks[track.name] = track
