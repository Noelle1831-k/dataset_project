"""Indexed in-memory repository for profiler records."""


class Repository:
    """A dict-backed collection with id lookup and ordered snapshots."""

    def __init__(self):
        self._items = {}

    def count(self):
        """Return the number of live records."""
        return len(self._items)

    def contains(self, identifier):
        """Report whether an identifier is currently registered."""
        return identifier in self._items

    def register(self, profile):
        """Insert a profile only when the identifier is free."""
        if profile.id in self._items:
            return False
        self._items[profile.id] = profile
        return True

    def force_insert(self, profile):
        """Insert a profile as a journal replay action."""
        self._items[profile.id] = profile

    def force_remove(self, identifier):
        """Remove a profile as a journal replay action."""
        self._items.pop(identifier, None)

    def get(self, identifier):
        """Look up a record or return None."""
        return self._items.get(identifier)

    def remove(self, identifier):
        """Remove a record and return it, or None when absent."""
        return self._items.pop(identifier, None)

    def replace(self, profile):
        """Store a replacement record while preserving identity."""
        self._items[profile.id] = profile

    def all_sorted(self):
        """Return every record ordered by ascending identifier."""
        return [self._items[key] for key in sorted(self._items)]

    def values(self):
        """Return an unordered list of live records."""
        return list(self._items.values())
