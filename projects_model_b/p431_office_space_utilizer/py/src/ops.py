"""Transactional mutation engine and policy validation."""
from domain import DomainError, build_workspace, checked_occupied, checked_seats
from lexer import LexError, parse_int, valid_identifier


class OperationEngine:
    """Apply stateful workspace mutations and record undo snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, wid, zone, seats_token, occupied_token):
        """Create one workspace after decoding and validating its fields."""
        if not valid_identifier(wid) or not valid_identifier(zone):
            raise LexError("BAD_ID")
        seats = parse_int(seats_token, 1, 1000)
        occupied = parse_int(occupied_token, 0, seats)
        workspace = build_workspace(wid, zone, seats, occupied)
        self.registry.add(workspace)
        self.journal.record(wid, None, "REGISTER")
        return workspace

    def update(self, wid, fields):
        """Apply an atomic partial update and preserve the previous record."""
        for key in fields:
            if key not in ("zone", "seats", "occupied"):
                raise LexError("BAD_FIELD")
        old = self.registry.get(wid)
        zone = old.zone
        seats = old.seats
        occupied = old.occupied
        if "zone" in fields:
            if not valid_identifier(fields["zone"]):
                raise LexError("BAD_ID")
            zone = fields["zone"]
        if "seats" in fields:
            seats = checked_seats(parse_int(fields["seats"]))
        if "occupied" in fields:
            occupied = parse_int(fields["occupied"])
        occupied = checked_occupied(occupied, seats)
        updated = build_workspace(wid, zone, seats, occupied)
        self.registry.replace(updated)
        self.journal.record(wid, old, "UPDATE")
        return updated

    def remove(self, wid):
        """Delete a workspace and preserve it for rollback."""
        old = self.registry.get(wid)
        self.registry.remove(wid)
        self.journal.record(wid, old, "REMOVE")
        return old

    def rollback(self, steps):
        """Undo the requested number of atomic mutations."""
        if steps < 1 or steps > self.journal.remaining():
            raise DomainError("ROLLBACK_RANGE")
        for _ in range(steps):
            wid, before, _action = self.journal.pop()
            if before is None:
                self.registry.remove(wid)
            elif self.registry.contains(wid):
                self.registry.replace(before)
            else:
                self.registry.add(before)
        return steps
