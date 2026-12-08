"""Indexed planet repository and aggregate counters."""
from domain import KIND_DEFAULTS, status_of


class Registry:
    """Owns the live colony map and enforces capacity."""

    def __init__(self, capacity=200):
        self.capacity = capacity
        self.planets = {}

    def add(self, planet):
        """Insert a new colony, returning False when full or duplicated."""
        if planet.pid in self.planets or len(self.planets) >= self.capacity:
            return False
        self.planets[planet.pid] = planet
        return True

    def remove(self, pid):
        """Delete a colony by identifier."""
        if pid not in self.planets:
            return False
        del self.planets[pid]
        return True

    def find(self, pid):
        """Look up one colony or return None."""
        return self.planets.get(pid)

    def count(self):
        """Return the live colony count."""
        return len(self.planets)

    def snapshot(self):
        """Create an independent map of cloned colonies."""
        return {pid: planet.clone() for pid, planet in self.planets.items()}

    def restore(self, snapshot):
        """Replace live state with cloned snapshot records."""
        self.planets = {pid: planet.clone()
                        for pid, planet in snapshot.items()}

    def sorted_planets(self):
        """Return colonies ordered by identifier."""
        return [self.planets[pid] for pid in sorted(self.planets)]

    def kind_count(self, kind):
        """Count colonies of one planet kind."""
        return sum(1 for planet in self.planets.values()
                   if planet.kind == kind)

    def status_counts(self):
        """Aggregate status labels in canonical order."""
        totals = {"THRIVING": 0, "STABLE": 0, "FRAGILE": 0, "HAZARD": 0}
        for planet in self.planets.values():
            totals[status_of(planet)] += 1
        return totals
