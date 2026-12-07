"""Indexed sample repository with aggregate accessors."""
from domain import Sample


class Registry:
    """Dictionary-backed repository keyed by stable sample id."""

    def __init__(self):
        self._items = {}

    def size(self):
        return len(self._items)

    def contains(self, sample_id):
        return sample_id in self._items

    def get(self, sample_id):
        return self._items.get(sample_id)

    def add(self, sample):
        if sample.sample_id in self._items:
            raise KeyError(sample.sample_id)
        self._items[sample.sample_id] = sample

    def replace(self, sample):
        if sample.sample_id not in self._items:
            raise KeyError(sample.sample_id)
        self._items[sample.sample_id] = sample

    def remove(self, sample_id):
        if sample_id not in self._items:
            raise KeyError(sample_id)
        del self._items[sample_id]

    def all_samples(self):
        return list(self._items.values())

    def counters(self):
        total_value = 0
        total_weight = 0
        for sample in self._items.values():
            total_value += sample.value
            total_weight += sample.weight
        return {
            "count": len(self._items),
            "total_value": total_value,
            "total_weight": total_weight,
        }

    def groups(self):
        return {sample.group for sample in self._items.values()}

    def rebuild(self, samples):
        self._items = {sample.sample_id: sample for sample in samples}
