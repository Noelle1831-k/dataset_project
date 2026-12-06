"""Entity containers and indexed lookup for datasets and labeled samples."""

MAX_DATASETS = 64
MAX_SAMPLES = 256


class Sample:
    """A labeled row; features are stored as an immutable tuple."""

    def __init__(self, sample_id, label, features):
        self.sample_id = sample_id
        self.label = label
        self.features = tuple(features)

    def copy(self):
        return Sample(self.sample_id, self.label, self.features)


class Dataset:
    """A dataset owns its rows and the currently trained neighbour count."""

    def __init__(self, dataset_id, feature_count, class_count):
        self.dataset_id = dataset_id
        self.feature_count = feature_count
        self.class_count = class_count
        self.samples = {}
        self.model_k = 0

    def sample_list(self):
        """Stable insertion-independent iteration order."""
        return sorted(self.samples.values(), key=lambda item: item.sample_id)

    def used_classes(self):
        return sorted({item.label for item in self.samples.values()})


class State:
    """Top-level registry with explicit capacity checks."""

    def __init__(self):
        self.datasets = {}
        self.history = []

    def find_dataset(self, dataset_id):
        return self.datasets.get(dataset_id)

    def add_dataset(self, dataset):
        if len(self.datasets) >= MAX_DATASETS:
            return False
        self.datasets[dataset.dataset_id] = dataset
        return True

    def remove_dataset(self, dataset_id):
        return self.datasets.pop(dataset_id, None)

    def set_sample(self, dataset, sample):
        if sample.sample_id not in dataset.samples:
            if len(dataset.samples) >= MAX_SAMPLES:
                return False
        dataset.samples[sample.sample_id] = sample
        return True

    def remove_sample(self, dataset, sample_id):
        return dataset.samples.pop(sample_id, None)

    def sample_count(self):
        total = 0
        for dataset in self.datasets.values():
            total += len(dataset.samples)
        return total
