"""Indexed trip repository plus aggregate counters."""


class Registry:
    """Identifier-keyed store with deterministic iteration order."""

    def __init__(self):
        self._trips = {}

    def add(self, trip):
        if trip.trip_id in self._trips:
            return False
        self._trips[trip.trip_id] = trip
        return True

    def put(self, trip):
        self._trips[trip.trip_id] = trip

    def remove(self, trip_id):
        return self._trips.pop(trip_id, None)

    def get(self, trip_id):
        return self._trips.get(trip_id)

    def has(self, trip_id):
        return trip_id in self._trips

    def ids(self):
        return sorted(self._trips.keys())

    def all(self):
        return [self._trips[key] for key in self.ids()]

    def size(self):
        return len(self._trips)

    def count_mode(self, mode):
        total = 0
        for trip in self._trips.values():
            if trip.mode == mode:
                total += 1
        return total

    def totals(self):
        days = 0
        budget = 0
        for trip in self._trips.values():
            days += trip.days
            budget += trip.budget
        return days, budget
