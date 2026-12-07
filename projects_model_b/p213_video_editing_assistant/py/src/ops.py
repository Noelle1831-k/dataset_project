"""Stateful mutation policy and rollback orchestration."""

from domain import make_clip, update_clip
from journal import JournalLog


class OperationEngine:
    """Coordinates repository writes and journal snapshots."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def _mark(self):
        self.journal.record(self.registry.snapshot())

    def register(self, cid, duration, quality, motion, tilt):
        """Register a clip and emit its initial edit plan."""
        if self.registry.has(cid):
            return ["ERR DUP_ID"]
        try:
            clip = make_clip(cid, duration, quality, motion, tilt)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        self._mark()
        self.registry.add(clip)
        return [f"OK REGISTERED id={cid} score={clip['score']} action={clip['action']}"]

    def update(self, cid, quality, motion, tilt):
        """Update supplied metrics and recompute the edit plan."""
        if not self.registry.has(cid):
            return ["ERR NOT_FOUND"]
        src = self.registry.get(cid)
        try:
            clip = update_clip(src, quality, motion, tilt)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        self._mark()
        self.registry.replace(clip)
        return [f"OK UPDATED id={cid} score={clip['score']} action={clip['action']}"]

    def remove(self, cid):
        """Remove a clip with a recoverable journal entry."""
        if not self.registry.has(cid):
            return ["ERR NOT_FOUND"]
        self._mark()
        self.registry.drop(cid)
        return [f"OK REMOVED id={cid}"]

    def rollback(self, steps):
        """Undo a contiguous suffix of journaled mutations."""
        try:
            snapshot = self.journal.undo(steps)
        except ValueError as exc:
            return ["ERR " + str(exc)]
        self.registry.restore(snapshot)
        return [f"OK ROLLBACK steps={steps} restored={self.registry.size()}"]
