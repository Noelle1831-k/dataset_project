"""Snapshot stack powering UNDO and inverse state replay."""


class History:
    """LIFO of (layer id, previous layer or None) snapshots."""

    def __init__(self):
        self.entries = []
        self.limit = 4096

    def record(self, lid, previous):
        """Call before mutating: None means the layer did not exist yet."""
        self.entries.append((lid, previous))
        if len(self.entries) > self.limit:
            del self.entries[0]

    def depth(self):
        return len(self.entries)

    def can_undo(self, count):
        return count >= 1 and count <= len(self.entries)

    def undo(self, store, count):
        """Replay snapshots newest-first; returns the number actually restored."""
        done = 0
        while done < count and self.entries:
            lid, previous = self.entries.pop()
            if previous is None:
                store.remove(lid)
            else:
                store.layers[lid] = previous
                if lid not in store.order:
                    store.order.append(lid)
            done += 1
        return done
