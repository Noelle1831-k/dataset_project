"""Transactional journal of inverse operations for rollback replay."""

from dataclasses import dataclass
import domain


@dataclass
class Entry:
    """One reversible mutation checkpoint."""
    kind: str
    rid: str
    before: object
    revision_before: int


class JournalLog:
    """LIFO log holding enough state to undo each mutation."""

    def __init__(self):
        self.entries = []

    def record(self, kind, rid, before, revision_before):
        snapshot = None if before is None else domain.clone_recipe(before)
        self.entries.append(Entry(kind, rid, snapshot, revision_before))

    def depth(self):
        return len(self.entries)

    def can_rollback(self, steps):
        return steps >= 1 and steps <= len(self.entries)

    def pop(self):
        return self.entries.pop()

    def peek_kind(self):
        if not self.entries:
            return None
        return self.entries[-1].kind

    def clear(self):
        self.entries = []

    def kinds(self):
        return [entry.kind for entry in self.entries]
