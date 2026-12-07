"""Stateful track operations, policy checks, and journal commits."""

from domain import build_track, apply_edits
from journal import JournalLog
from registry import Registry


def failed(code):
    return False, [f"ERR {code}"]


class OperationEngine:
    """Coordinates the live registry with the snapshot journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(self.registry)

    def commit(self):
        return self.journal.version + 1 if self.journal.snapshots else 0

    def commit_current(self):
        """Persist current state as the next version."""
        return self.journal.record(self.registry)

    def load(self, track_id, key, style, level, notes):
        """Create a fresh track; duplicate ids are rejected before mutation."""
        if self.registry.exists(track_id):
            return failed("EXISTS")
        track = build_track(track_id, key, style, level, notes)
        self.registry.add(track)
        version = self.commit_current()
        line = (f"OK LOAD id={track_id} version={version} score={track.score} "
                f"harmony={len(track.harmony)}")
        return True, [line]

    def harmonize(self, track_id, level, style):
        """Recompute a track, optionally changing level or style first."""
        track = self.registry.get(track_id)
        if track is None:
            return failed("NOT_FOUND")
        next_level = track.level if level is None else level
        next_style = track.style if style is None else style
        updated = apply_edits(track, track.key, next_style, next_level, track.notes)
        self.registry.add(updated)
        version = self.commit_current()
        line = (f"OK HARMONIZE id={track_id} version={version} "
                f"score={updated.score} harmony={len(updated.harmony)}")
        return True, [line]

    def update(self, track_id, edits):
        """Apply selected field edits and recompute derived harmony state."""
        track = self.registry.get(track_id)
        if track is None:
            return failed("NOT_FOUND")
        key = edits.get("key", track.key)
        style = edits.get("style", track.style)
        level = edits.get("level", track.level)
        notes = edits.get("notes", track.notes)
        updated = apply_edits(track, key, style, level, notes)
        self.registry.add(updated)
        version = self.commit_current()
        line = (f"OK UPDATE id={track_id} version={version} "
                f"score={updated.score} harmony={len(updated.harmony)}")
        return True, [line]

    def remove(self, track_id):
        """Delete a registered track and record the resulting state."""
        if self.registry.remove(track_id) is None:
            return failed("NOT_FOUND")
        version = self.commit_current()
        line = f"OK REMOVE id={track_id} version={version} tracks={self.registry.count()}"
        return True, [line]

    def rollback(self, version):
        """Replay a snapshot and truncate the abandoned future branch."""
        if not self.journal.restore(version, self.registry):
            return failed("RANGE")
        line = f"OK ROLLBACK version={version} tracks={self.registry.count()}"
        return True, [line]
