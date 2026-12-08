"""Indexed facility repository and aggregate counters."""
from domain import Facility


class Registry:
    """Ordered facility collection with an identifier index."""

    def __init__(self):
        self.items = []
        self.index = {}

    def clear(self):
        """Discard all facilities."""
        self.items = []
        self.index = {}

    def add(self, facility):
        """Insert a unique facility and return it."""
        self.items.append(facility)
        self.index[facility.fid] = len(self.items) - 1
        return facility

    def get(self, fid):
        """Look up a facility by identifier."""
        pos = self.index.get(fid)
        return self.items[pos] if pos is not None else None

    def update(self, fid, appeal, capacity):
        """Mutate editable attributes in place."""
        facility = self.get(fid)
        if facility is None:
            return None
        facility.appeal = appeal
        facility.capacity = capacity
        return facility

    def remove(self, fid):
        """Remove a facility and rebuild the compact index."""
        facility = self.get(fid)
        if facility is None:
            return None
        self.items.remove(facility)
        self.index = {item.fid: pos for pos, item in enumerate(self.items)}
        return facility

    def all(self):
        """Return facilities in construction order."""
        return self.items

    def restore(self, facilities):
        """Replace contents from a snapshot's facility list."""
        self.clear()
        for item in facilities:
            self.add(Facility(item.fid, item.kind, item.cost, item.appeal, item.capacity))

    def count(self):
        """Return the current facility count."""
        return len(self.items)
