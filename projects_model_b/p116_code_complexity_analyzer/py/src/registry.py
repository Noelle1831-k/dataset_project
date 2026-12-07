"""Indexed repository for code-unit records."""


class Repository:
    def __init__(self):
        self._items = {}

    def insert(self, record):
        """Insert only when the identifier is new."""
        if record.ident in self._items:
            return False
        self._items[record.ident] = record
        return True

    def put(self, record):
        """Unconditionally store a record (used by replay)."""
        self._items[record.ident] = record

    def find(self, ident):
        return self._items.get(ident)

    def discard(self, ident):
        """Remove an identifier if present."""
        if ident in self._items:
            del self._items[ident]
            return True
        return False

    def values(self):
        """Return records in identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)


class Counters:
    def __init__(self):
        self.registrations = 0
        self.updates = 0
        self.removals = 0

    def note(self, command):
        if command == "REGISTER":
            self.registrations += 1
        elif command == "UPDATE":
            self.updates += 1
        elif command == "REMOVE":
            self.removals += 1
        return self
