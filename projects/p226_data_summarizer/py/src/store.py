"""Core dataset containers, insertion order and id indexing."""

MAX_DATASETS = 32
MAX_ROWS = 2000


class Record:
    """One observation with an immutable id and mutable payload fields."""

    __slots__ = ("rid", "name", "group", "value")

    def __init__(self, rid, name, group, value):
        self.rid = rid
        self.name = name
        self.group = group
        self.value = value


class Dataset:
    """Ordered record list plus a monotonically increasing id counter."""

    def __init__(self, name):
        self.name = name
        self.records = []
        self.next_id = 1

    def size(self):
        return len(self.records)


class Store:
    """All datasets, looked up by their unique identifier."""

    def __init__(self):
        self.datasets = {}
        self.order = []

    def count(self):
        return len(self.datasets)

    def find(self, name):
        if name in self.datasets:
            return self.datasets[name]
        return None

    def create(self, name):
        dataset = Dataset(name)
        self.datasets[name] = dataset
        self.order.append(name)
        return dataset

    def row_index(self, dataset, rid):
        index = 0
        while index < len(dataset.records):
            if dataset.records[index].rid == rid:
                return index
            index += 1
        return -1

    def remove_at(self, dataset, index):
        if index < 0 or index >= len(dataset.records):
            return None
        record = dataset.records.pop(index)
        return record

    def insert_at(self, dataset, record, index):
        if index < 0 or index > len(dataset.records):
            index = len(dataset.records)
        dataset.records.insert(index, record)
        return record

    def allocate(self, dataset):
        rid = dataset.next_id
        dataset.next_id += 1
        return rid
