"""Indexed gradient repository with aggregate counters."""
from domain import Gradient, Stop


class Registry:
    """Dictionary-backed store keyed by gradient identifier."""

    def __init__(self):
        self.items = {}

    def add(self, gradient):
        """Insert a gradient; False when the identifier is already taken."""
        if gradient.gid in self.items:
            return False
        self.items[gradient.gid] = gradient
        return True

    def get(self, gid):
        return self.items.get(gid)

    def remove(self, gid):
        if gid in self.items:
            del self.items[gid]
            return True
        return False

    def all(self):
        """Return every gradient ordered by identifier."""
        return [self.items[gid] for gid in sorted(self.items)]

    def count(self):
        return len(self.items)

    def stop_total(self):
        total = 0
        for gradient in self.items.values():
            total += len(gradient.stops)
        return total

    def clone(self):
        """Deep copy of the store, used for rollback snapshots."""
        copy = Registry()
        for gradient in self.all():
            stops = [Stop(s.pos, s.rgb, s.alpha) for s in gradient.stops]
            copy.items[gradient.gid] = Gradient(
                gradient.gid,
                gradient.gtype,
                gradient.angle,
                gradient.opacity,
                stops,
            )
        return copy

    def restore(self, snapshot):
        """Replace live contents with a cloned snapshot."""
        self.items = snapshot.clone().items
