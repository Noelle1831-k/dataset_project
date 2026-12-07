"""Transaction journal with snapshots and deterministic rollback replay."""

from dataclasses import dataclass
from typing import Optional

from domain import Entry, Profile


@dataclass
class Change:
    """A before-image for one successful mutation."""
    kind: str
    user: str = ""
    profile: Optional[Profile] = None
    entry: Optional[Entry] = None


class JournalLog:
    """Append-only operation log; each record can restore one prior state."""

    def __init__(self):
        self.records = []

    def record_profile(self, user, old):
        self.records.append(Change("profile", user=user, profile=old))

    def record_entry(self, kind, old, current):
        snapshot = old if old is not None else current
        self.records.append(Change(kind, user=snapshot.user, entry=snapshot))

    def undo(self, repository):
        if not self.records:
            return False
        change = self.records.pop()
        if change.kind == "profile":
            if change.profile is None:
                repository.remove_profile(change.user)
            else:
                repository.put_profile(change.profile)
        elif change.kind == "add":
            repository.remove_entry(change.entry.user, change.entry.book)
        else:
            repository.put_entry(change.entry)
        return True
