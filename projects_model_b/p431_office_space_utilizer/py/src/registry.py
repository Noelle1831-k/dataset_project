"""Indexed workspace repository and aggregate counters."""
from domain import DomainError


class Registry:
    """Dictionary-backed workspace store with stable ordered views."""

    def __init__(self):
        self._items = {}

    def __len__(self):
        return len(self._items)

    def contains(self, wid):
        """Report whether an identifier is present."""
        return wid in self._items

    def get(self, wid):
        """Fetch a required workspace or raise NOT_FOUND."""
        if wid not in self._items:
            raise DomainError("NOT_FOUND")
        return self._items[wid]

    def add(self, workspace):
        """Insert a new record, rejecting duplicate identifiers."""
        if workspace.wid in self._items:
            raise DomainError("DUPLICATE")
        self._items[workspace.wid] = workspace
        return workspace

    def replace(self, workspace):
        """Replace an existing record by identifier."""
        if workspace.wid not in self._items:
            raise DomainError("NOT_FOUND")
        self._items[workspace.wid] = workspace
        return workspace

    def remove(self, wid):
        """Delete and return an existing record."""
        workspace = self.get(wid)
        del self._items[wid]
        return workspace

    def ordered(self):
        """Return all records sorted lexicographically by id."""
        return [self._items[key] for key in sorted(self._items)]

    def totals(self):
        """Summarize seat and occupied totals plus record count."""
        seats = 0
        occupied = 0
        for workspace in self._items.values():
            seats += workspace.seats
            occupied += workspace.occupied
        return {"count": len(self._items), "seats": seats, "occupied": occupied}
