"""Stateful mutation policy for TimeTrack."""

from domain import MAX_ACTIVE, MAX_ROLLBACK, build_activity


class OperationEngine:
    """Applies mutations, enforces limits, and snapshots before each change."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def add(self, ident, category, minutes):
        """Create a uniquely identified activity."""
        if self.registry.find(ident) is not None:
            return ["ERR EXISTS"]
        if self.registry.active_count() >= MAX_ACTIVE:
            return ["ERR LIMIT"]
        self.journal.record(self.registry.snapshot())
        self.registry.insert(build_activity(ident, category, minutes))
        return [f"OK ADD {ident} {category} {minutes}"]

    def update(self, ident, minutes):
        """Change only the minute budget of an existing activity."""
        current = self.registry.find(ident)
        if current is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.snapshot())
        updated = self.registry.replace_minutes(ident, minutes)
        return [f"OK UPDATE {ident} {current.minutes} {updated.minutes}"]

    def remove(self, ident):
        """Delete an activity after journaling the prior state."""
        current = self.registry.find(ident)
        if current is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.snapshot())
        self.registry.remove(ident)
        return [f"OK REMOVE {ident} {current.minutes}"]

    def rollback(self, steps):
        """Undo up to steps mutations, reporting applied and remaining counts."""
        if steps > MAX_ROLLBACK:
            return ["ERR RANGE"]
        applied = self.journal.rollback(steps, self.registry)
        return [f"OK ROLLBACK {applied} {self.journal.depth()}"]
