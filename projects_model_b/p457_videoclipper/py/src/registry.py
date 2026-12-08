"""Indexed in-memory repository for clip entities."""


class Registry:
    """Dictionary-backed entity store with snapshot support."""

    def __init__(self):
        self._clips = {}

    def size(self):
        return len(self._clips)

    def has(self, ident):
        return ident in self._clips

    def get(self, ident):
        return self._clips.get(ident)

    def put(self, clip):
        self._clips[clip.ident] = clip

    def remove(self, ident):
        if ident not in self._clips:
            return None
        return self._clips.pop(ident)

    def all_clips(self):
        return list(self._clips.values())

    def source_counts(self):
        """Aggregate entity counts by source for deterministic counters."""
        counts = {}
        for clip in self._clips.values():
            counts[clip.source] = counts.get(clip.source, 0) + 1
        return counts

    def snapshot(self):
        return {ident: clip.clone() for ident, clip in self._clips.items()}

    def restore(self, snapshot):
        self._clips = {ident: clip.clone() for ident, clip in snapshot.items()}
        return len(self._clips)
