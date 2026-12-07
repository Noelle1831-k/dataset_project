"""Indexed repository of datasets."""
from domain import make_dataset


class Registry:
    """A tiny keyed collection with aggregate counters."""

    def __init__(self):
        self.items = {}
        self.created = 0

    def contains(self, ident):
        return ident in self.items

    def add(self, ident, ncols):
        dataset = make_dataset(ident, ncols)
        self.items[ident] = dataset
        self.created += 1
        return dataset

    def get(self, ident):
        return self.items.get(ident)

    def require(self, ident):
        dataset = self.items.get(ident)
        if dataset is None:
            raise KeyError(ident)
        return dataset

    def drop(self, ident):
        if ident not in self.items:
            return None
        self.created -= 1
        return self.items.pop(ident)

    def total_rows(self):
        total = 0
        for dataset in self.items.values():
            total += dataset.row_count()
        return total
