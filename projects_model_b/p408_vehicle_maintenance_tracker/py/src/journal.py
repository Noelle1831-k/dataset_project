"""Mutation journal with snapshot recording and reverse replay."""

from domain import DomainError


class JournalEntry:
    """One undoable mutation; service entries hold a full prior snapshot."""

    def __init__(self, kind, vehicle_id, snapshot=None):
        self.kind = kind
        self.vehicle_id = vehicle_id
        self.snapshot = snapshot


class JournalLog:
    """Bounded stack of recent register/service transactions."""

    def __init__(self, limit=1024):
        self._limit = limit
        self._entries = []

    def depth(self):
        return len(self._entries)

    def can_record(self):
        return len(self._entries) < self._limit

    def record_register(self, vehicle_id):
        """Record a registration that can be undone by deleting the vehicle."""
        if not self.can_record():
            raise DomainError("CAPACITY")
        self._entries.append(JournalEntry("REGISTER", vehicle_id))

    def record_service(self, vehicle_snapshot):
        """Record a service mutation by preserving the complete prior vehicle."""
        if not self.can_record():
            raise DomainError("CAPACITY")
        self._entries.append(
            JournalEntry("SERVICE", vehicle_snapshot.id, vehicle_snapshot)
        )

    def rollback(self, steps, repository):
        """Undo the newest transactions after validating the full request."""
        if steps < 1 or steps > len(self._entries):
            raise DomainError("RANGE")
        reverted = 0
        for _ in range(steps):
            entry = self._entries.pop()
            if entry.kind == "REGISTER":
                repository.remove(entry.vehicle_id)
            else:
                repository.replace(entry.snapshot)
            reverted += 1
        return reverted
