"""Indexed repository of travel records with aggregate counters."""


class TripRegistry:
    """Dictionary-backed repository keyed by trip id."""
    def __init__(self):
        self._items = {}

    def get(self, trip_id):
        """Look up a trip, returning None when absent."""
        return self._items.get(trip_id)

    def add(self, trip):
        """Insert a new trip, refusing duplicate identifiers."""
        if trip.id in self._items:
            return "EXISTS"
        self._items[trip.id] = trip
        return ""

    def remove(self, trip_id):
        """Remove and return a trip, or None when it is absent."""
        return self._items.pop(trip_id, None)

    def replace(self, trip):
        """Replace an existing id after a successful update."""
        self._items[trip.id] = trip

    def restore(self, trip_id, snapshot):
        """Restore a journal snapshot, handling add/remove inverses."""
        if snapshot is None:
            self._items.pop(trip_id, None)
        else:
            self._items[trip_id] = snapshot

    def items(self):
        """Return records in ascending id order for deterministic scans."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def counters(self):
        """Aggregate day and cost totals for quick reporting."""
        total_days = 0
        total_cost = 0
        for trip in self._items.values():
            total_days += trip.days
            total_cost += trip.cost
        return {"count": len(self._items), "total_days": total_days, "total_cost": total_cost}
