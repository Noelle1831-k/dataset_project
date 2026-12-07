"""Indexed in-memory frame repository with aggregate counters."""

from domain import DomainError


class Registry:
    """Stores frames by identifier and exposes safe lookup helpers."""

    def __init__(self):
        self._frames = {}
        self.additions = 0
        self.removals = 0

    def count(self):
        """Return the number of currently registered profiles."""
        return len(self._frames)

    def contains(self, frame_id):
        """Check identifier membership without raising."""
        return frame_id in self._frames

    def get(self, frame_id):
        """Look up a frame or reject with a stable not-found code."""
        frame = self._frames.get(frame_id)
        if frame is None:
            raise DomainError("NOT_FOUND")
        return frame

    def add(self, frame):
        """Insert a unique frame profile."""
        if frame.frame_id in self._frames:
            raise DomainError("CONFLICT")
        self._frames[frame.frame_id] = frame
        self.additions += 1

    def replace(self, frame):
        """Replace an existing profile after validation elsewhere."""
        if frame.frame_id not in self._frames:
            raise DomainError("NOT_FOUND")
        self._frames[frame.frame_id] = frame

    def remove(self, frame_id):
        """Delete an existing profile and update the removal counter."""
        if frame_id not in self._frames:
            raise DomainError("NOT_FOUND")
        del self._frames[frame_id]
        self.removals += 1

    def all_frames(self):
        """Return a deterministic identifier-ordered view."""
        return [self._frames[key] for key in sorted(self._frames)]

    def snapshot(self):
        """Create a shallow structural copy suitable for journaling."""
        return dict(self._frames)

    def restore(self, snapshot):
        """Atomically replace all repository contents."""
        self._frames = dict(snapshot)

    def stats(self):
        """Expose compact aggregate counters for reports."""
        return (self.additions, self.removals, len(self._frames))
