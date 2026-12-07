"""Indexed body repository with capacity checks and aggregate counters."""
from domain import DomainError, MAX_BODIES, ST_DUP_ID, ST_CAPACITY, ST_NOT_FOUND


class Registry:
    """A small identifier-indexed collection of immutable body values."""

    def __init__(self):
        self._bodies = {}

    def ensure_new(self, ident):
        """Check duplicate and capacity constraints before journaling."""
        if ident in self._bodies:
            raise DomainError(ST_DUP_ID, "duplicate identifier")
        if len(self._bodies) >= MAX_BODIES:
            raise DomainError(ST_CAPACITY, "registry capacity")

    def add(self, body):
        """Insert a previously checked body."""
        self.ensure_new(body.ident)
        self._bodies[body.ident] = body

    def get(self, ident):
        """Return a body or raise the not-found domain status."""
        if ident not in self._bodies:
            raise DomainError(ST_NOT_FOUND, "body not found")
        return self._bodies[ident]

    def replace(self, body):
        """Replace an existing value, preserving identifier lookup."""
        self.get(body.ident)
        self._bodies[body.ident] = body

    def remove(self, ident):
        """Delete one body and return its final value."""
        body = self.get(ident)
        del self._bodies[ident]
        return body

    def count(self):
        """Number of resident bodies."""
        return len(self._bodies)

    def all_bodies(self):
        """Return values for scanning; callers must not mutate the registry."""
        return list(self._bodies.values())

    def snapshot(self):
        """Copy immutable values into a restorable history payload."""
        return list(self._bodies.values())

    def restore(self, bodies):
        """Replace the index with a snapshot list."""
        self._bodies = {body.ident: body for body in bodies}

    def aggregate(self):
        """Compute mass, momentum and kinetic-energy rollups in one scan."""
        mass_total = 0
        momentum = 0
        energy_total = 0
        for body in self._bodies.values():
            mass_total += body.mass
            momentum += body.mass * body.v
            energy_total += body.energy()
        return {
            "mass": mass_total,
            "momentum": momentum,
            "energy": energy_total,
        }
