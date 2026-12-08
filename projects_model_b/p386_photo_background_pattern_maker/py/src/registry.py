"""Indexed canvas repository with stable insertion order."""
import copy


class Registry:
    """Owns canvases and exposes aggregate counters."""

    def __init__(self):
        self._items = {}
        self._order = []

    def add(self, canvas):
        """Insert a canvas; return False when the id already exists."""
        if canvas.ident in self._items:
            return False
        self._items[canvas.ident] = canvas
        self._order.append(canvas.ident)
        return True

    def get(self, ident):
        """Look up one canvas or None."""
        return self._items.get(ident)

    def canvases(self):
        """Return entities in creation order."""
        return [self._items[key] for key in self._order]

    def count(self):
        """Number of registered canvases."""
        return len(self._order)

    def patterned_count(self):
        """Number of canvases carrying a pattern layer."""
        total = 0
        for canvas in self.canvases():
            if canvas.has_pattern():
                total += 1
        return total

    def snapshot(self):
        """Capture an isolated deep copy for journaling."""
        return {"order": list(self._order), "items": copy.deepcopy(self._items)}

    def restore(self, snap):
        """Replace state from a previously captured snapshot."""
        self._order = list(snap["order"])
        self._items = copy.deepcopy(snap["items"])
