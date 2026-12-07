"""Stateful domain operations and policy enforcement."""

from domain import (
    STATUS_CLOSED,
    build_trip,
    clone_trip,
    compute_score,
    is_open,
    check_ranges,
    status_transition,
)
from journal import ADD, DEL, PATCH, JournalLog
from registry import Registry


class OperationEngine:
    """Applies mutating commands against registry plus journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, trip_id, name, route, dist, mins, budget):
        """Create a new ACTIVE trip; duplicate ids are rejected."""
        if self.registry.has(trip_id):
            return None, "DUP_ID"
        trip = build_trip(trip_id, name, route, dist, mins, budget, "ACTIVE")
        self.registry.add(trip)
        self.journal.record_add(trip)
        return trip, None

    def update(self, trip_id, fields):
        """Patch allowed scalar fields and recompute the score."""
        current = self.registry.get(trip_id)
        if current is None:
            return None, "NOT_FOUND"
        if not is_open(current):
            return None, "CLOSED"
        if not fields:
            return None, "NO_FIELDS"
        before = clone_trip(current)
        dist = fields.get("dist", current.dist)
        mins = fields.get("mins", current.mins)
        budget = fields.get("budget", current.budget)
        route = fields.get("route", current.route)
        status = status_transition(current.status, fields.get("status", current.status))
        check_ranges(dist, mins, budget)
        after = build_trip(trip_id, current.name, route, dist, mins, budget, status)
        self.registry.replace(after)
        self.journal.record_patch(before, after)
        return after, None

    def remove(self, trip_id):
        """Delete a trip, refusing closed records."""
        current = self.registry.get(trip_id)
        if current is None:
            return None, "NOT_FOUND"
        if current.status == STATUS_CLOSED:
            return None, "CLOSED"
        removed = self.registry.drop(trip_id)
        self.journal.record_del(removed)
        return removed, None

    def rollback(self, steps):
        """Replay up to `steps` entries, restoring prior state."""
        applied = 0
        while applied < steps:
            entry = self.journal.pop()
            if entry is None:
                break
            self._invert(entry)
            applied += 1
        return applied, self.journal.depth()

    def _invert(self, entry):
        """Undo exactly one journal entry."""
        if entry.kind == ADD:
            self.registry.drop(entry.trip_id)
            return
        if entry.kind == DEL:
            if entry.before is not None:
                self.registry.add(clone_trip(entry.before))
            return
        if entry.kind == PATCH and entry.before is not None:
            self.registry.replace(clone_trip(entry.before))

    def touch_score(self, trip_id):
        """Recompute and store a trip's score from its own fields."""
        current = self.registry.get(trip_id)
        if current is None:
            return None, "NOT_FOUND"
        updated = clone_trip(current)
        updated.score = compute_score(updated.dist, updated.mins, updated.budget)
        self.registry.replace(updated)
        return updated, None
