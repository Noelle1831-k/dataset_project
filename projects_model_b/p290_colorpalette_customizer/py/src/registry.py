"""Indexed swatch repository with snapshot support."""

from domain import DomainError


class Registry:
    """A dictionary-backed collection keyed by stable color identifiers."""

    def __init__(self):
        self._items = {}

    def count(self):
        """Return the number of currently registered swatches."""
        return len(self._items)

    def has(self, ident):
        """Check membership without raising a lookup error."""
        return ident in self._items

    def add(self, color):
        """Insert a new swatch, rejecting duplicate identifiers."""
        if color.ident in self._items:
            raise DomainError("DUPLICATE")
        self._items[color.ident] = color

    def get(self, ident):
        """Return a swatch by id or raise NOT_FOUND."""
        if ident not in self._items:
            raise DomainError("NOT_FOUND")
        return self._items[ident]

    def update(self, color):
        """Replace an existing swatch after its invariant checks passed."""
        if color.ident not in self._items:
            raise DomainError("NOT_FOUND")
        self._items[color.ident] = color

    def remove(self, ident):
        """Delete a swatch and return it for callers that need diagnostics."""
        if ident not in self._items:
            raise DomainError("NOT_FOUND")
        return self._items.pop(ident)

    def values(self):
        """Return a detached id-sorted view suitable for deterministic scans."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture immutable swatch references as a rollback checkpoint."""
        return dict(self._items)

    def restore(self, state):
        """Replace the full index with a previously captured state."""
        self._items = dict(state)
