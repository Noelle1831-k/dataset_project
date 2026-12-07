"""Dataset container with capacity checks and deterministic id ordering."""

from parser import MAX_DATASETS


class Dataset:
    """A named multiset of tokens."""

    def __init__(self, ds_id):
        self.ds_id = ds_id
        self.tokens = []

    def total(self):
        return len(self.tokens)

    def token_counts(self):
        counts = {}
        for token in self.tokens:
            counts[token] = counts.get(token, 0) + 1
        return counts

    def copy_tokens(self):
        return list(self.tokens)


class Store:
    """All datasets keyed by id; insertion order never affects output."""

    def __init__(self):
        self.data = {}

    def get(self, ds_id):
        return self.data.get(ds_id)

    def count(self):
        return len(self.data)

    def sorted_ids(self):
        return sorted(self.data.keys())

    def can_create(self):
        return len(self.data) < MAX_DATASETS

    def create(self, ds_id):
        if not self.can_create():
            return None
        dataset = Dataset(ds_id)
        self.data[ds_id] = dataset
        return dataset

    def remove(self, ds_id):
        dataset = self.data.pop(ds_id, None)
        return dataset
