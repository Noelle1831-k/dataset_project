"""Indexed celestial body repository with per-kind aggregate counters."""

from domain import KINDS


class Registry:
    """Insertion-ordered store of Body records keyed by identifier."""

    def __init__(self):
        self._bodies = {}
        self._counts = {}
        for kind in KINDS:
            self._counts[kind] = 0

    def count(self):
        """Return the number of catalogued bodies."""
        return len(self._bodies)

    def has(self, body_id):
        """Return True when the identifier is present."""
        return body_id in self._bodies

    def get(self, body_id):
        """Return the Body for an identifier, or None."""
        return self._bodies.get(body_id)

    def add(self, body):
        """Insert a new body; return False when the identifier is taken."""
        if body.body_id in self._bodies:
            return False
        self._bodies[body.body_id] = body
        self._counts[body.kind] += 1
        return True

    def replace(self, body):
        """Overwrite an existing body, keeping kind counters consistent."""
        old = self._bodies.get(body.body_id)
        if old is not None:
            self._counts[old.kind] -= 1
        self._counts[body.kind] += 1
        self._bodies[body.body_id] = body

    def remove(self, body_id):
        """Delete a body and return it, or None when absent."""
        body = self._bodies.pop(body_id, None)
        if body is None:
            return None
        self._counts[body.kind] -= 1
        return body

    def values(self):
        """Return the bodies in insertion order."""
        return list(self._bodies.values())

    def kind_count(self, kind):
        """Return the number of bodies of a given kind."""
        return self._counts.get(kind, 0)

    def all_kind_counts(self):
        """Return kind counters as an ordered list of pairs."""
        return [(kind, self._counts[kind]) for kind in KINDS]
