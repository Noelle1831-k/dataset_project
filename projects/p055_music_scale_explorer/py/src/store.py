"""Core scale registry: fixed capacity slots, lookup by identifier."""

CAPACITY = 64


class Scale:
    """A single registered musical scale."""

    def __init__(self, sid, name, root, degrees):
        self.id = sid
        self.name = name
        self.root = root
        self.degrees = list(degrees)
        self.plays = 0
        self.rev = 1

    def span(self):
        """Width of the scale in semitones."""
        last = self.degrees[len(self.degrees) - 1]
        first = self.degrees[0]
        return last - first

    def degree_count(self):
        return len(self.degrees)

    def note_at(self, index):
        """Pitch class for a zero-based ascending note position."""
        base = self.root + self.degrees[index % len(self.degrees)]
        return base % 12

    def copy(self):
        clone = Scale(self.id, self.name, self.root, self.degrees)
        clone.plays = self.plays
        clone.rev = self.rev
        return clone


class Store:
    """Registry of scales held in insertion order."""

    def __init__(self):
        self.slots = []

    def count(self):
        return len(self.slots)

    def is_full(self):
        return len(self.slots) >= CAPACITY

    def find_index(self, sid):
        for idx in range(len(self.slots)):
            if self.slots[idx].id == sid:
                return idx
        return -1

    def get(self, sid):
        idx = self.find_index(sid)
        if idx < 0:
            return None
        return self.slots[idx]

    def insert(self, scale):
        if self.is_full():
            return False
        self.slots.append(scale)
        return True

    def remove(self, sid):
        idx = self.find_index(sid)
        if idx < 0:
            return None
        gone = self.slots.pop(idx)
        return gone

    def restore(self, scale):
        """Re-insert at the original ordering position when possible."""
        if self.is_full():
            return False
        self.slots.append(scale)
        return True

    def all_scales(self):
        return list(self.slots)
