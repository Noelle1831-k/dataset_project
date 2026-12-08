"""Indexed in-memory repository for racer entities."""

from domain import clone_racer, is_active


class Registry:
    """A dict-backed set with deterministic counters and snapshots."""

    def __init__(self):
        self._items = {}

    def add(self, racer):
        """Insert a racer; callers reject duplicates first."""
        self._items[racer.racer_id] = racer

    def get(self, racer_id):
        """Look up a racer without throwing."""
        return self._items.get(racer_id)

    def require(self, racer_id):
        """Look up a racer and report NOT_FOUND when absent."""
        racer = self._items.get(racer_id)
        if racer is None:
            raise KeyError(racer_id)
        return racer

    def remove(self, racer_id):
        """Delete one racer and return it."""
        racer = self.require(racer_id)
        del self._items[racer_id]
        return racer

    def contains(self, racer_id):
        """Check identifier membership."""
        return racer_id in self._items

    def values(self):
        """Return racers in insertion order."""
        return list(self._items.values())

    def count(self):
        """Return total racer count."""
        return len(self._items)

    def active_count(self):
        """Count racers still able to advance."""
        return sum(1 for racer in self._items.values() if is_active(racer))

    def finished_count(self):
        """Count racers that crossed the finish line."""
        return sum(1 for racer in self._items.values() if racer.status == "finished")

    def snapshot(self):
        """Deep-copy all racers for transactional restoration."""
        return [clone_racer(racer) for racer in self._items.values()]

    def replace(self, racers):
        """Replace the repository from a journal snapshot."""
        self._items = {racer.racer_id: racer for racer in racers}
