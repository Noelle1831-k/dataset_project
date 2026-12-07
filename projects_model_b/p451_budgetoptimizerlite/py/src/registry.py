"""Indexed envelope repository with aggregate counters and lookups."""

from domain import Envelope


class Registry:
    """Insertion-ordered envelope store keyed by identifier."""

    def __init__(self):
        """Start with an empty index and an empty ordering list."""
        self._by_id = {}
        self._seq = []

    def has(self, ident):
        """Membership test without materialising the envelope."""
        return ident in self._by_id

    def get(self, ident):
        """Return the envelope or None when the id is unknown."""
        return self._by_id.get(ident)

    def add(self, env):
        """Insert a fresh envelope, preserving the insertion order."""
        if env.ident not in self._by_id:
            self._seq.append(env.ident)
        self._by_id[env.ident] = env

    def drop(self, ident):
        """Remove an envelope and return it, or None when absent."""
        env = self._by_id.pop(ident, None)
        if env is not None:
            self._seq = [key for key in self._seq if key != ident]
        return env

    def count(self):
        """Number of live envelopes."""
        return len(self._seq)

    def items(self):
        """Live envelopes in stable insertion order."""
        return [self._by_id[key] for key in self._seq]

    def load(self, envelopes):
        """Replace the whole index from a restored snapshot."""
        self._by_id = {}
        self._seq = []
        for env in envelopes:
            self.add(env)

    def total_limit(self):
        """Sum of all envelope limits in cents."""
        total = 0
        for env in self.items():
            total += env.limit
        return total

    def total_spent(self):
        """Sum of all recorded spending in cents."""
        total = 0
        for env in self.items():
            total += env.spent
        return total

    def count_status(self, status):
        """Count envelopes currently classified as the given status."""
        total = 0
        for env in self.items():
            if env.status() == status:
                total += 1
        return total

    def spent_values(self):
        """Spent column as a plain integer list for statistics."""
        values = []
        for env in self.items():
            values.append(env.spent)
        return values
