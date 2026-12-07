"""Stateful domain operations and mutation policy."""
from domain import Profile, build_profile, STATUS_ACTIVE


class OperationEngine:
    """Coordinates registry mutations with durable journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pid, age, city, interests):
        """Create a profile and journal the insertion."""
        if self.registry.get(pid) is not None:
            return "DUPLICATE", None
        try:
            profile = build_profile(pid, age, city, interests)
        except ValueError:
            return "BAD_ARG", None
        self.registry.add(profile)
        self.journal.record("REGISTER", pid, None)
        return "OK", pid

    def update(self, pid, age, city, interests):
        """Replace mutable fields while retaining the prior snapshot."""
        current = self.registry.get(pid)
        if current is None:
            return "NOT_FOUND", None
        try:
            profile = build_profile(pid, age, city, interests)
        except ValueError:
            return "BAD_ARG", None
        self.journal.record("UPDATE", pid, current)
        self.registry.replace(profile)
        return "OK", pid

    def remove(self, pid):
        """Delete an active profile and retain a rollback snapshot."""
        current = self.registry.get(pid)
        if current is None or current.status != STATUS_ACTIVE:
            return "NOT_FOUND", None
        self.journal.record("REMOVE", pid, current)
        self.registry.remove(pid)
        return "OK", pid

    def rollback(self, steps):
        """Replay at most `steps` newest journal entries."""
        if steps > self.journal.depth():
            return "EMPTY", None
        for _ in range(steps):
            entry = self.journal.pop()
            if entry is not None:
                from journal import replay_entry
                replay_entry(entry, self.registry)
        return "OK", (steps, self.journal.depth())
