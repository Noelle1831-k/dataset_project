"""Undo stack: records inverse state and replays it on request."""

from store import MAX_HISTORY, copy_object


class History:
    """Bounded stack of before-images for catalog mutations."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record(self, oid, before):
        """Push a before-image; None means the object did not exist."""
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        entry = {"id": oid, "before": copy_object(before)}
        self.entries.append(entry)

    def undo(self, catalog):
        """Restore the newest before-image. Returns True when applied."""
        if not self.entries:
            return False
        entry = self.entries.pop()
        oid = entry["id"]
        before = entry["before"]
        if before is None:
            catalog.remove(oid)
            return True
        current = catalog.find(oid)
        if current is None:
            catalog.insert(before)
        else:
            for field in ("name", "kind", "ra", "dec", "mag", "const"):
                current[field] = before[field]
        return True

    def clear(self):
        self.entries = []

    def describe(self):
        """Compact render of the recorded ids, newest last."""
        parts = []
        for entry in self.entries:
            parts.append(str(entry["id"]))
        return " ".join(parts)
