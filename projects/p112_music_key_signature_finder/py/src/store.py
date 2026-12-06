"""Entity storage for note collections indexed by positive integer id."""


class Session:
    """One stored collection of pitch classes."""

    __slots__ = ("ident", "notes")

    def __init__(self, ident, notes):
        self.ident = ident
        self.notes = list(notes)

    def replace(self, notes):
        self.notes = list(notes)

    def size(self):
        return len(self.notes)


class Store:
    """Dictionary-backed collection store with explicit lifecycle helpers."""

    def __init__(self):
        self.items = {}

    def count(self):
        return len(self.items)

    def has(self, ident):
        return ident in self.items

    def get(self, ident):
        return self.items.get(ident)

    def insert(self, ident, notes):
        if ident in self.items:
            return False
        self.items[ident] = Session(ident, notes)
        return True

    def update(self, ident, notes):
        session = self.items.get(ident)
        if session is None:
            return False
        session.replace(notes)
        return True

    def remove(self, ident):
        if ident not in self.items:
            return None
        old = self.items.pop(ident)
        return old.notes

    def ids(self):
        return sorted(self.items.keys())

    def clear(self):
        self.items.clear()
