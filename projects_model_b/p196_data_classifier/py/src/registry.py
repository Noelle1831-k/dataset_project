"""Indexed in-memory sample repository."""

from domain import Sample


class Registry:
    """Identifier-indexed collection with deterministic snapshots."""

    def __init__(self):
        self._items = {}

    def add(self, sample):
        """Insert a sample unless the identifier already exists."""
        if sample.ident in self._items:
            return False
        self._items[sample.ident] = sample
        return True

    def update(self, sample):
        """Replace an existing sample, preserving its identifier."""
        if sample.ident not in self._items:
            return False
        self._items[sample.ident] = sample
        return True

    def remove(self, ident):
        """Delete a sample by identifier."""
        if ident not in self._items:
            return False
        del self._items[ident]
        return True

    def get(self, ident):
        """Return a sample or None."""
        return self._items.get(ident)

    def count(self):
        """Return the number of stored samples."""
        return len(self._items)

    def all_samples(self):
        """Return samples ordered by identifier."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Return a detached dictionary snapshot."""
        return dict(self._items)

    def restore(self, snapshot):
        """Replace contents from a trusted snapshot."""
        self._items = dict(snapshot)


def empty_registry():
    """Construct an empty repository."""
    return Registry()


def sample_copy(sample):
    """Defensive copy for callers that need detached entities."""
    return Sample(sample.ident, sample.label, sample.x, sample.y)
