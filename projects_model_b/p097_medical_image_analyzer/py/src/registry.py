"""Indexed in-memory repository for imaging studies."""

from domain import MODALITIES


class Registry:
    """Owns study entities and provides lookup/aggregate helpers."""

    def __init__(self):
        self._items = {}

    def has(self, ident):
        return ident in self._items

    def add(self, study):
        self._items[study.ident] = study

    def get(self, ident):
        return self._items.get(ident)

    def remove(self, ident):
        return self._items.pop(ident, None)

    def count(self):
        return len(self._items)

    def studies(self):
        return sorted(self._items.values(), key=lambda item: item.ident)

    def modality_counts(self):
        """Aggregate study counts by modality."""
        counts = {name: 0 for name in MODALITIES}
        for study in self._items.values():
            counts[study.modality] += 1
        return counts

    def snapshot(self):
        return [study for study in self._items.values()]

    def restore(self, studies):
        self._items = {study.ident: study for study in studies}
