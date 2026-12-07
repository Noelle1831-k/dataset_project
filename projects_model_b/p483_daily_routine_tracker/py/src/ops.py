"""Stateful command operations with uniform protocol results."""
from domain import build_routine

class OperationEngine:
    """Applies mutations atomically after journaling the prior state."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, rid, name, target, priority, days_mask):
        """Create a routine unless its id is already live."""
        if self.registry.contains(rid):
            return {"ok": False, "code": "DUPLICATE_ID"}
        routine = build_routine(rid, name, target, priority, days_mask)
        self.journal.record(self.registry)
        self.registry.add(routine)
        version = self.registry.bump_version()
        return {"ok": True, "id": rid, "version": version}

    def log(self, rid, slot, minutes):
        """Write or overwrite one horizon slot log."""
        routine = self.registry.find(rid)
        if routine is None:
            return {"ok": False, "code": "NOT_FOUND"}
        self.journal.record(self.registry)
        routine.logs[slot] = minutes
        version = self.registry.bump_version()
        return {"ok": True, "id": rid, "version": version}

    def update(self, rid, target=None, priority=None, days_mask=None):
        """Apply one or more policy/schedule fields in place."""
        routine = self.registry.find(rid)
        if routine is None:
            return {"ok": False, "code": "NOT_FOUND"}
        if target is None and priority is None and days_mask is None:
            return {"ok": False, "code": "MISSING_ARG"}
        self.journal.record(self.registry)
        if target is not None:
            routine.target = target
        if priority is not None:
            routine.priority = priority
        if days_mask is not None:
            routine.days_mask = days_mask
        version = self.registry.bump_version()
        return {"ok": True, "id": rid, "version": version}

    def remove(self, rid):
        """Delete a routine while preserving undo history."""
        if not self.registry.contains(rid):
            return {"ok": False, "code": "NOT_FOUND"}
        self.journal.record(self.registry)
        self.registry.remove(rid)
        version = self.registry.bump_version()
        return {"ok": True, "id": rid, "version": version}

    def rollback(self):
        """Undo the most recent successful mutation."""
        version = self.journal.rollback(self.registry)
        if version is None:
            return {"ok": False, "code": "EMPTY_JOURNAL"}
        return {"ok": True, "version": version}
