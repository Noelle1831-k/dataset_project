"""Scale entity container with deterministic id ordered iteration."""


class Scale:
    """One named scale: tonic pitch class plus ascending semitone offsets."""

    def __init__(self, scale_id, root, pattern):
        self.scale_id = scale_id
        self.root = root
        self.pattern = list(pattern)

    def degrees(self):
        return len(self.pattern)

    def span(self):
        return self.pattern[len(self.pattern) - 1]


class Store:
    """Dictionary backed collection that keeps lookups O(1)."""

    def __init__(self):
        self.items = {}
        self.sequence = 0

    def get(self, scale_id):
        return self.items.get(scale_id)

    def has(self, scale_id):
        return scale_id in self.items

    def put(self, scale):
        if scale.scale_id not in self.items:
            self.sequence += 1
        self.items[scale.scale_id] = scale
        return scale

    def remove(self, scale_id):
        if scale_id in self.items:
            del self.items[scale_id]
            return True
        return False

    def count(self):
        return len(self.items)

    def all_sorted(self):
        """Total order by identifier so aggregates never depend on insertion."""
        ids = sorted(self.items.keys())
        ordered = []
        for scale_id in ids:
            ordered.append(self.items[scale_id])
        return ordered
