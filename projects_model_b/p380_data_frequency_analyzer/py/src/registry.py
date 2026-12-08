"""Indexed dataset repository with counters, lookups and full snapshots."""

from domain import MAX_DATASETS, Dataset


class Registry:
    """Dictionary-backed store of datasets plus running aggregate counters."""

    def __init__(self):
        self.datasets = {}
        self.observations = 0
        self.revision = 0
        self.next_seq = 1

    def get(self, ds_id):
        """Look up a dataset by id, or None when absent."""
        return self.datasets.get(ds_id)

    def exists(self, ds_id):
        """Membership test that does not materialize a dataset."""
        return ds_id in self.datasets

    def size(self):
        """Number of registered datasets."""
        return len(self.datasets)

    def create(self, ds_id, label):
        """Insert a fresh dataset, or None when the registry is full."""
        if len(self.datasets) >= MAX_DATASETS:
            return None
        dataset = Dataset(ds_id, label, self.next_seq)
        self.next_seq += 1
        self.datasets[ds_id] = dataset
        return dataset

    def add_value(self, dataset, value):
        """Record an observation and update the global counter."""
        if not dataset.add(value):
            return False
        self.observations += 1
        return True

    def ordered(self):
        """Datasets sorted by id for stable listings."""
        return [self.datasets[key] for key in sorted(self.datasets)]

    def snapshot(self):
        """Deep copy of all state, safe to retain in an undo stack."""
        copies = {}
        for key, dataset in self.datasets.items():
            copies[key] = dataset.clone()
        return {
            "datasets": copies,
            "observations": self.observations,
            "revision": self.revision,
            "next_seq": self.next_seq,
        }

    def restore(self, snap):
        """Replace live state with a detached copy of a snapshot."""
        copies = {}
        for key, dataset in snap["datasets"].items():
            copies[key] = dataset.clone()
        self.datasets = copies
        self.observations = snap["observations"]
        self.revision = snap["revision"]
        self.next_seq = snap["next_seq"]

    def mark_mutation(self):
        """Advance the net-applied-mutation revision counter."""
        self.revision += 1
