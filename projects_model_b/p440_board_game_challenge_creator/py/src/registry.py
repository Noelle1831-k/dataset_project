"""Indexed challenge repository with revision tracking and snapshots."""


class Repository:
    """Dictionary-backed store keyed by canonical challenge id."""

    def __init__(self):
        self._items = {}
        self.rev = 0

    def add(self, challenge):
        """Insert a challenge, rejecting duplicate ids."""
        if challenge.cid in self._items:
            return "DUPLICATE"
        self._items[challenge.cid] = challenge
        self.rev += 1
        return ""

    def get(self, cid):
        """Lookup helper returning None for an unknown id."""
        return self._items.get(cid)

    def has(self, cid):
        return cid in self._items

    def size(self):
        return len(self._items)

    def ids(self):
        """Ordered id list so scans stay deterministic."""
        return sorted(self._items.keys())

    def all(self):
        """Every live challenge in id order."""
        rows = []
        for cid in self.ids():
            rows.append(self._items[cid])
        return rows

    def bump(self):
        self.rev += 1
        return self.rev

    def snapshot(self):
        """Capture revision plus a deep copy of every entity."""
        frozen = {}
        for cid, challenge in self._items.items():
            frozen[cid] = challenge.copy()
        return (self.rev, frozen)

    def restore(self, snapshot):
        """Replace live state with a previously captured snapshot."""
        rev, frozen = snapshot
        self._items = frozen
        self.rev = rev
