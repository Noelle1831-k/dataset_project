"""Indexed trip repository with status aggregate counters."""
from domain import STATUS_ACTIVE, STATUS_DONE, STATUS_PLANNED


class Registry:
    """Dictionary-backed repository preserving no presentation order."""

    def __init__(self):
        self._trips = {}
        self._sequence = 0

    def put(self, trip):
        """Insert or replace a trip and return the stored object."""
        self._trips[trip.tid] = trip
        self._sequence += 1
        return trip

    def get(self, tid):
        """Look up a trip by identifier, or None when absent."""
        return self._trips.get(tid)

    def remove(self, tid):
        """Delete a trip, returning the removed object or None."""
        return self._trips.pop(tid, None)

    def all_trips(self):
        """Return a shallow list copy for filtering and reporting."""
        return list(self._trips.values())

    def size(self):
        """Current number of registered entities."""
        return len(self._trips)

    def count_status(self, status):
        """Count entities in one lifecycle state."""
        total = 0
        for trip in self._trips.values():
            if trip.status == status:
                total += 1
        return total

    def status_counts(self):
        """Return planned, active and done counters together."""
        return (
            self.count_status(STATUS_PLANNED),
            self.count_status(STATUS_ACTIVE),
            self.count_status(STATUS_DONE),
        )

    def mode_counts(self):
        """Mode histogram used by report analytics."""
        histogram = {}
        for trip in self._trips.values():
            histogram[trip.mode] = histogram.get(trip.mode, 0) + 1
        return histogram
