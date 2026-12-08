"""Indexed member repository with lookup helpers and aggregate counters."""

from domain import MAX_MEMBERS


class Registry:
    """Dictionary-backed roster keyed by member id."""

    def __init__(self):
        self._items = {}
        self.registered = 0
        self.removed = 0

    def __len__(self):
        return len(self._items)

    def size(self):
        """Number of live members."""
        return len(self._items)

    def has(self, ident):
        """Membership test used before UPDATE / REMOVE."""
        return ident in self._items

    def get(self, ident):
        """Return the member or None."""
        return self._items.get(ident)

    def add(self, member):
        """Insert a new member; returns an error code or None."""
        if len(self._items) >= MAX_MEMBERS:
            return "TOO_MANY"
        if member.ident in self._items:
            return "DUPLICATE"
        self._items[member.ident] = member
        self.registered += 1
        return None

    def replace(self, member):
        """Overwrite an existing member in place."""
        self._items[member.ident] = member

    def remove(self, ident):
        """Delete a member and return it, counting the removal."""
        member = self._items.pop(ident, None)
        if member is not None:
            self.removed += 1
        return member

    def restore(self, member):
        """Re-insert a member without touching event counters (undo path)."""
        self._items[member.ident] = member

    def discard(self, ident):
        """Drop a member silently (undo path for REGISTER)."""
        self._items.pop(ident, None)

    def ids(self):
        """Sorted live ids, the canonical deterministic order."""
        return sorted(self._items)

    def members(self):
        """All live members sorted by id."""
        return [self._items[ident] for ident in self.ids()]

    def column_sums(self):
        """Aggregate (atk, def, sup) totals across the roster."""
        atk_total = 0
        def_total = 0
        sup_total = 0
        for member in self._items.values():
            atk_total += member.atk
            def_total += member.guard
            sup_total += member.sup
        return atk_total, def_total, sup_total
