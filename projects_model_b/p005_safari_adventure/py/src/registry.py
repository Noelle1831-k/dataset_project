"""Indexed repository for sightings with aggregate counters."""
from domain import Sighting


class Registry:
    """An id-keyed collection that also exposes common rollups."""

    def __init__(self):
        self._by_id = {}

    def clear(self):
        """Drop every entity and start an empty index."""
        self._by_id = {}

    def has(self, ident):
        """Return whether an id is present."""
        return ident in self._by_id

    def add(self, sighting):
        """Insert a sighting, returning False when its id already exists."""
        if sighting.ident in self._by_id:
            return False
        self._by_id[sighting.ident] = sighting
        return True

    def get(self, ident):
        """Look up one entity without raising on absence."""
        return self._by_id.get(ident)

    def all(self):
        """Return every entity in insertion order."""
        return list(self._by_id.values())

    def count(self):
        """Length of the indexed entity set."""
        return len(self._by_id)

    def total_value(self):
        """Sum of all immutable sighting values."""
        total = 0
        for sighting in self._by_id.values():
            total += sighting.value
        return total

    def conserved_count(self):
        """Number of sightings with at least one conservation effort."""
        return sum(1 for item in self._by_id.values() if item.conservation > 0)

    def photographed_count(self):
        """Number of sightings with at least one photograph."""
        return sum(1 for item in self._by_id.values() if item.photos > 0)

    def to_state(self):
        """Serialize the repository for a journal frame."""
        return [item.to_state() for item in self._by_id.values()]

    def restore(self, states):
        """Replace contents from a trusted journal frame."""
        self._by_id = {}
        for state in states:
            item = Sighting.from_state(state)
            self._by_id[item.ident] = item
