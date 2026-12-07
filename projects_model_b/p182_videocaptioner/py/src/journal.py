"""Mutation journal and rollback replay support."""

from dataclasses import dataclass

from lexer import InputError


@dataclass
class JournalEntry:
    """One reversible state change and the snapshots it needs."""

    kind: str
    track_id: str
    cue: object = None
    previous: object = None


class JournalLog:
    """A LIFO transaction log of successful domain mutations."""

    def __init__(self):
        self.entries = []

    def record(self, kind, track_id, cue=None, previous=None):
        """Append a successful mutation, storing values before later mutation."""
        entry = JournalEntry(kind, track_id, cue, previous)
        self.entries.append(entry)

    def size(self):
        """Return the number of replayable entries."""
        return len(self.entries)

    def rewind(self, steps):
        """Detach the newest steps and return them in reverse chronological order."""
        if not self.entries:
            raise InputError("EMPTY")
        if steps < 1 or steps > len(self.entries):
            raise InputError("RANGE")
        cut = len(self.entries) - steps
        detached = self.entries[cut:]
        del self.entries[cut:]
        detached.reverse()
        return detached
