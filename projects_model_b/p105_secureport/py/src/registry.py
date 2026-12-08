"""Indexed repository for SecurePort records."""


class Repository:
    """Dictionary-backed entity store with aggregate counters."""

    def __init__(self):
        """Create an empty indexed repository."""
        self.items = {}

    def get(self, ident):
        """Look up a record by exact identifier."""
        return self.items.get(ident)

    def contains(self, ident):
        """Report whether an identifier, active or removed, exists."""
        return ident in self.items

    def add(self, entry):
        """Insert a new record, rejecting duplicate identifiers."""
        if entry.ident in self.items:
            return False
        self.items[entry.ident] = entry
        return True

    def remove(self, ident):
        """Soft-delete an active record so rollback can restore it."""
        entry = self.items.get(ident)
        if entry is None or not entry.active:
            return False
        entry.active = False
        return True

    def all(self):
        """Return records in stable identifier order."""
        return [self.items[key] for key in sorted(self.items)]

    def active(self):
        """Return only records currently authorizing traffic."""
        return [entry for entry in self.all() if entry.active]

    def counters(self):
        """Compute active and blocked totals for policy reporting."""
        current = self.active()
        blocked = sum(1 for entry in current if entry.blocked())
        return len(current), blocked

    def snapshot(self):
        """Capture deep copies of every record for an undo point."""
        return [entry.clone() for entry in self.all()]

    def restore(self, state):
        """Replace all records with a previously captured snapshot."""
        self.items = {entry.ident: entry.clone() for entry in state}
