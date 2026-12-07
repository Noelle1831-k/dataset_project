"""Append-only transaction journal and snapshot payloads."""

from dataclasses import dataclass

REGISTER = "REGISTER"
LOG = "LOG"
UPDATE = "UPDATE"
REMOVE = "REMOVE"


@dataclass
class JournalEntry:
    """Enough state to reverse one successful mutation."""

    kind: str
    athlete: str
    game: str = ""
    score: int = 0
    minutes: int = 0
    seq: int = 0


class JournalLog:
    """Reverse-order mutation history."""

    def __init__(self):
        self.entries = []

    def depth(self):
        """Number of reversible mutations."""
        return len(self.entries)

    def record(self, entry):
        """Commit one mutation to history."""
        self.entries.append(entry)

    def pop(self):
        """Remove and return the latest entry, or None."""
        if not self.entries:
            return None
        return self.entries.pop()

    def replay_payloads(self):
        """Yield entries oldest-first for diagnostics or replay tooling."""
        for entry in self.entries:
            yield entry
