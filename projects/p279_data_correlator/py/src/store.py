"""Dataset container, indexed lookup and bounded point storage."""

MAX_DATASETS = 128
MAX_POINTS = 512


class Dataset:
    __slots__ = ("ds_id", "name", "xs", "ys")

    def __init__(self, ds_id, name):
        self.ds_id = ds_id
        self.name = name
        self.xs = []
        self.ys = []

    def size(self):
        return len(self.xs)

    def append(self, x, y):
        self.xs.append(x)
        self.ys.append(y)

    def remove_last(self):
        if self.xs:
            self.xs.pop()
            self.ys.pop()

    def insert(self, idx, x, y):
        self.xs.insert(idx, x)
        self.ys.insert(idx, y)


class Store:
    def __init__(self):
        self.data = {}

    def count(self):
        return len(self.data)

    def at_limit(self):
        return len(self.data) >= MAX_DATASETS

    def get(self, ds_id):
        return self.data.get(ds_id)

    def create(self, ds_id, name):
        item = Dataset(ds_id, name)
        self.data[ds_id] = item
        return item

    def drop(self, ds_id):
        if ds_id in self.data:
            del self.data[ds_id]

    def sorted_ids(self):
        return sorted(self.data.keys())
