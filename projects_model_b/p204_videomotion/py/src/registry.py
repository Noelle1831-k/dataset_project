"""Indexed clip repository, lookup helpers and aggregate counters."""


class Registry:
    """Insertion-ordered clip store with mutation counters."""

    def __init__(self):
        self.clips = {}
        self.counters = {"adds": 0, "marks": 0, "deletes": 0, "rollbacks": 0}

    def add(self, clip):
        """Insert a clip, refusing identifier reuse."""
        if clip.clip_id in self.clips:
            return False
        self.clips[clip.clip_id] = clip
        self.counters["adds"] += 1
        return True

    def get(self, clip_id):
        """Look up a clip by identifier, None when absent."""
        return self.clips.get(clip_id)

    def remove(self, clip_id):
        """Delete a clip and report whether it existed."""
        clip = self.clips.pop(clip_id, None)
        if clip is None:
            return False
        self.counters["deletes"] += 1
        return True

    def size(self):
        """Number of registered clips."""
        return len(self.clips)

    def ids(self):
        """Identifier list in registration order."""
        return list(self.clips.keys())

    def total_marks(self):
        """Sum of every clip's sample count."""
        return sum(clip.mark_count for clip in self.clips.values())

    def note(self, event):
        """Bump a named aggregate counter."""
        if event in self.counters:
            self.counters[event] += 1

    def snapshot_counters(self):
        """Immutable copy of the counter table."""
        return dict(self.counters)
