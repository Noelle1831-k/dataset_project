"""Indexed condition repository with deterministic sorted views."""
from domain import MAX_RECORDS


class Registry:
    """Insertion-agnostic map of condition id to entity."""

    def __init__(self):
        self._items = {}

    def count(self):
        return len(self._items)

    def get(self, cid):
        return self._items.get(cid)

    def add(self, cond):
        if cond.cid in self._items or len(self._items) >= MAX_RECORDS:
            return False
        self._items[cond.cid] = cond
        return True

    def replace(self, cond):
        if cond.cid not in self._items:
            return False
        self._items[cond.cid] = cond
        return True

    def remove(self, cid):
        if cid not in self._items:
            return False
        del self._items[cid]
        return True

    def ids(self):
        return sorted(self._items.keys())

    def values(self):
        """All entities ordered by id, the canonical traversal."""
        return [self._items[cid] for cid in sorted(self._items)]

    def with_symptom(self, symptom):
        return [cond for cond in self.values() if cond.has_symptom(symptom)]

    def symptom_union(self):
        union = set()
        for cond in self._items.values():
            union.update(cond.symptoms)
        return sorted(union)

    def snapshot(self):
        return [cond.copy() for cond in self.values()]

    def restore(self, frame):
        self._items = {cond.cid: cond.copy() for cond in frame}
