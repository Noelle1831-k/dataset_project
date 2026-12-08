"""Indexed chord repository with stable insertion order."""

from domain import Chord, clone_chords


class Registry:
    """Stores chords by ID and keeps an ordered progression view."""

    __slots__ = ("items", "order")

    def __init__(self):
        self.items = {}
        self.order = []

    def count(self):
        return len(self.order)

    def has(self, cid):
        return cid in self.items

    def get(self, cid):
        return self.items.get(cid)

    def previous_root(self, cid):
        """Return the root immediately before a chord, if any."""
        position = self.order.index(cid)
        if position == 0:
            return None
        return self.items[self.order[position - 1]].root

    def add(self, cid, root, quality, beats):
        if cid in self.items:
            raise ValueError("duplicate")
        chord = Chord(cid, root, quality, beats, len(self.order))
        self.items[cid] = chord
        self.order.append(cid)
        return chord

    def update(self, cid, field, value):
        """Replace one field while preserving the chord's position."""
        old = self.items[cid]
        root = value if field == "root" else old.root
        quality = value if field == "quality" else old.quality
        beats = value if field == "beats" else old.beats
        replacement = Chord(cid, root, quality, beats, old.seq)
        self.items[cid] = replacement
        return replacement

    def remove(self, cid):
        del self.items[cid]
        self.order.remove(cid)
        self._reindex()

    def _reindex(self):
        for position, cid in enumerate(self.order):
            self.items[cid].seq = position

    def snapshot(self):
        """Capture progression order and field values."""
        return clone_chords([self.items[cid] for cid in self.order])

    def restore(self, snapshot):
        """Replace all state from a journal snapshot."""
        self.items = {}
        self.order = []
        for chord in snapshot:
            copy = chord.clone()
            self.items[copy.cid] = copy
            self.order.append(copy.cid)
