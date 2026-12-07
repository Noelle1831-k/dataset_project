"""Indexed trip repository with aggregate counters."""

from domain import STATUS_CLOSED, clone_trip


class Registry:
    """Primary key -> Trip map plus cached running totals."""

    def __init__(self):
        self.items = {}
        self.dist_total = 0
        self.mins_total = 0
        self.budget_total = 0

    def size(self):
        """Number of registered trips."""
        return len(self.items)

    def has(self, trip_id):
        """Membership test by primary key."""
        return trip_id in self.items

    def get(self, trip_id):
        """Lookup returning None when the key is absent."""
        trip = self.items.get(trip_id)
        return None if trip is None else trip

    def add(self, trip):
        """Insert a trip and fold its counters in."""
        self.items[trip.trip_id] = trip
        self.dist_total += trip.dist
        self.mins_total += trip.mins
        self.budget_total += trip.budget

    def replace(self, trip):
        """Swap a trip in place, rebalancing the counters."""
        old = self.items.get(trip.trip_id)
        if old is not None:
            self._uncount(old)
        self.items[trip.trip_id] = trip
        self.dist_total += trip.dist
        self.mins_total += trip.mins
        self.budget_total += trip.budget

    def drop(self, trip_id):
        """Remove a key and return the evicted trip (or None)."""
        trip = self.items.pop(trip_id, None)
        if trip is not None:
            self._uncount(trip)
        return trip

    def _uncount(self, trip):
        """Subtract one trip's contribution from the running totals."""
        self.dist_total -= trip.dist
        self.mins_total -= trip.mins
        self.budget_total -= trip.budget

    def ordered(self, descending=False):
        """All trips sorted by ascending (or descending) primary key."""
        keys = sorted(self.items.keys(), reverse=descending)
        return [self.items[key] for key in keys]

    def route_ids(self, route):
        """All ids whose route code matches exactly."""
        found = []
        for trip in self.items.values():
            if trip.route == route:
                found.append(trip.trip_id)
        return sorted(found)

    def closed_budget(self):
        """Total budget held by closed trips, in cents."""
        total = 0
        for trip in self.items.values():
            if trip.status == STATUS_CLOSED:
                total += trip.budget
        return total

    def snapshot_all(self):
        """Deep copy of every trip, used for journal replay."""
        copies = {}
        for key, trip in self.items.items():
            copies[key] = clone_trip(trip)
        return copies
