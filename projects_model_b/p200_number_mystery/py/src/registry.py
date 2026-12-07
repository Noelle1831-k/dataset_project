"""Indexed clue repository with stable ids and aggregate helpers."""

from domain import Entry, make_entry, VALUE_MAX, VALUE_MIN

MAX_ENTRIES = 256


class Registry:
    """List-backed repository with an id lookup map."""

    def __init__(self):
        self.items = []
        self.index = {}
        self.next_id = 1

    def clear(self):
        """Remove every clue and reset id allocation."""
        self.items = []
        self.index = {}
        self.next_id = 1

    def add(self, value):
        """Append a valid clue and return its entity, or None on overflow."""
        if len(self.items) >= MAX_ENTRIES:
            return None
        entity = make_entry(self.next_id, value)
        if entity is None:
            return None
        self.items.append(entity)
        self.index[entity.ident] = len(self.items) - 1
        self.next_id += 1
        return entity

    def find(self, ident):
        """Look up a clue by id, returning None when absent."""
        position = self.index.get(ident)
        return self.items[position] if position is not None else None

    def count(self):
        """Return the number of stored clues."""
        return len(self.items)

    def total(self):
        """Return the integer sum of all clue values."""
        total = 0
        for entry in self.items:
            total += entry.value
        return total

    def value_count(self, wanted):
        """Count clues equal to a target value."""
        matched = 0
        for entry in self.items:
            if entry.value == wanted:
                matched += 1
        return matched

    def snapshot(self):
        """Capture the mutable repository fields for rollback."""
        return {
            "entries": [(entry.ident, entry.value) for entry in self.items],
            "next_id": self.next_id,
        }

    def restore(self, snapshot):
        """Replace repository contents from a journal snapshot."""
        self.clear()
        for ident, value in snapshot["entries"]:
            entity = Entry(ident, value)
            self.items.append(entity)
            self.index[ident] = len(self.items) - 1
        self.next_id = snapshot["next_id"]

    def values(self):
        """Return a detached list of clue values for sorting and metrics."""
        values = []
        for entry in self.items:
            values.append(entry.value)
        return values


def clamp_value(value):
    """Boundary guard used by callers that need a fast range check."""
    return value >= VALUE_MIN and value <= VALUE_MAX
