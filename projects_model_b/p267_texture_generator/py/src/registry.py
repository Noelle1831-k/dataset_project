"""Indexed texture repository with lookup helpers and aggregate counters."""


class Registry:
    """Insertion-ordered entity store keyed by texture identifier."""

    def __init__(self):
        self._items = {}
        self._order = []
        self._stats = {"define": 0, "update": 0, "remove": 0}

    def count(self):
        return len(self._order)

    def has(self, tid):
        return tid in self._items

    def get(self, tid):
        return self._items.get(tid)

    def add(self, tex):
        """Insert a new texture; the caller guarantees a unique identifier."""
        self._items[tex.tid] = tex
        self._order.append(tex.tid)
        return tex

    def replace(self, tex):
        """Swap an existing texture in place, preserving insertion order."""
        if tex.tid not in self._items:
            return None
        self._items[tex.tid] = tex
        return tex

    def remove(self, tid):
        """Delete a texture and its order slot; returns the dropped entity."""
        if tid not in self._items:
            return None
        tex = self._items.pop(tid)
        self._order = [item for item in self._order if item != tid]
        return tex

    def ids(self):
        return list(self._order)

    def values(self):
        return [self._items[tid] for tid in self._order]

    def bump(self, name):
        """Increment one aggregate operation counter."""
        if name in self._stats:
            self._stats[name] += 1
            return self._stats[name]
        return 0

    def counter(self, name):
        return self._stats.get(name, 0)

    def total_of(self, name):
        """Sum one integer field over every stored texture."""
        total = 0
        for tex in self.values():
            total += tex.value_of(name)
        return total

    def snapshot(self):
        """Detached copy of the whole store used by the journal."""
        clones = {tid: tex.clone() for tid, tex in self._items.items()}
        return clones, list(self._order)

    def restore(self, snapshot):
        """Reinstall a snapshot produced by snapshot()."""
        clones, order = snapshot
        self._items = {tid: tex.clone() for tid, tex in clones.items()}
        self._order = list(order)
        return self.count()
