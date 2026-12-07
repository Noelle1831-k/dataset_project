"""Indexed photo repository with ordered iteration and counters."""


class Registry:
    """Maps photo identifiers to mutable raster entities."""

    def __init__(self):
        self._photos = []
        self._index = {}

    def add(self, photo):
        """Insert a photo; duplicate identifiers are rejected."""
        if photo.pid in self._index:
            return False
        self._index[photo.pid] = len(self._photos)
        self._photos.append(photo)
        return True

    def find(self, pid):
        """Look up a photo by identifier, returning None when absent."""
        if pid is None or pid not in self._index:
            return None
        return self._photos[self._index[pid]]

    def all(self):
        """Snapshot of the insertion-ordered photo list."""
        return list(self._photos)

    def ids(self):
        """Identifiers sorted ascending for deterministic listings."""
        return sorted(self._index.keys())

    def count(self):
        """Number of registered photos."""
        return len(self._photos)

    def __contains__(self, pid):
        return pid in self._index
