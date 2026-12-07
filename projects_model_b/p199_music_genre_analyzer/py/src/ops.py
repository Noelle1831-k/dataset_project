"""Stateful mutation policy and rollback orchestration."""
from domain import make_track, ranges_valid, with_updates


class OperationEngine:
    """Coordinates the registry with its journal of reversible actions."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, ident, genre, confidence, energy, tempo):
        """Register a bounded track and return a protocol result."""
        if not ranges_valid(confidence, energy, tempo):
            return False, "ERR RANGE"
        if self.registry.get(ident) is not None:
            return False, "ERR DUP_ID"
        track = make_track(ident, genre, confidence, energy, tempo)
        self.registry.add(track)
        self.journal.record("REGISTER", ident)
        return True, f"OK REGISTERED {ident} {genre} {confidence}"

    def update(self, ident, changes):
        """Apply a partial feature update and journal the prior entity."""
        track = self.registry.get(ident)
        if track is None:
            return False, "ERR NOT_FOUND"
        candidate = with_updates(track, changes)
        if not ranges_valid(candidate.confidence, candidate.energy, candidate.tempo):
            return False, "ERR RANGE"
        self.registry.replace(candidate)
        self.journal.record("UPDATE", ident, track)
        return True, f"OK UPDATED {ident} {candidate.confidence} {candidate.energy} {candidate.tempo}"

    def remove(self, ident):
        """Delete a registered track while preserving its undo image."""
        track = self.registry.remove(ident)
        if track is None:
            return False, "ERR NOT_FOUND"
        self.journal.record("REMOVE", ident, track)
        return True, f"OK REMOVED {ident}"

    def rollback(self):
        """Reverse the latest journal entry."""
        entry = self.journal.pop()
        if entry is None:
            return False, "ERR EMPTY"
        if entry.operation == "REGISTER":
            self.registry.remove(entry.ident)
        elif entry.operation == "UPDATE":
            self.registry.replace(entry.prior)
        elif entry.operation == "REMOVE":
            self.registry.put_back(entry.prior)
        return True, f"OK ROLLBACK {entry.operation} {entry.ident}"
