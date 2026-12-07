"""Stateful framing operations and catalogue policy gates."""

from domain import DomainError
from registry import Registry

MAX_FRAMES = 256


class OperationEngine:
    """Coordinates registry mutations with journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, frame):
        """Add a frame if catalogue capacity and uniqueness allow it."""
        if self.registry.count() >= MAX_FRAMES:
            raise DomainError("EMPTY")
        if self.registry.contains(frame.frame_id):
            raise DomainError("CONFLICT")
        self.journal.record(self.registry.snapshot())
        self.registry.add(frame)
        revision = self.journal.bump()
        return "OK REGISTER %s rev=%d" % (frame.frame_id, revision)

    def update(self, frame_id, changes):
        """Apply a validated set of field replacements atomically."""
        current = self.registry.get(frame_id)
        candidate = current
        for key, value in changes:
            candidate = candidate.with_field(key, value)
        self.journal.record(self.registry.snapshot())
        self.registry.replace(candidate)
        revision = self.journal.bump()
        return "OK UPDATE %s rev=%d" % (frame_id, revision)

    def remove(self, frame_id):
        """Delete one frame while preserving an undo snapshot."""
        self.registry.get(frame_id)
        self.journal.record(self.registry.snapshot())
        self.registry.remove(frame_id)
        revision = self.journal.bump()
        return "OK REMOVE %s rev=%d" % (frame_id, revision)

    def rollback(self, steps):
        """Replay history backwards by a caller-supplied number of mutations."""
        if steps < 1 or steps > self.journal.depth():
            raise DomainError("ROLLBACK_RANGE")
        snapshot = self.journal.rewind(steps)
        self.registry.restore(snapshot)
        revision = self.journal.bump()
        return ("OK ROLLBACK steps=%d frames=%d rev=%d" %
                (steps, self.registry.count(), revision))

    def policy_band(self, frame):
        """Classify a frame score into a non-output policy tier."""
        score = frame.score()
        if score >= 1200:
            return "studio"
        if score >= 600:
            return "portrait"
        return "casual"
