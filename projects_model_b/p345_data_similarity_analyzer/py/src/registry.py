"""Indexed dataset repository and aggregate counters."""
from domain import Dataset

class Registry:
    """Dictionary-backed repository with deterministic id ordering."""
    def __init__(self):
        self.records = {}

    def register(self, dataset):
        if dataset.name in self.records:
            return False
        self.records[dataset.name] = dataset
        return True

    def update(self, dataset):
        if dataset.name not in self.records:
            return False
        self.records[dataset.name] = dataset
        return True

    def remove(self, name):
        if name not in self.records:
            return False
        del self.records[name]
        return True

    def get(self, name):
        return self.records.get(name)

    def contains(self, name):
        return name in self.records

    def count(self):
        return len(self.records)

    def ids(self):
        return sorted(self.records.keys())

    def export_state(self):
        """Capture token lists independently of live Dataset objects."""
        state = {}
        for name in self.records:
            state[name] = list(self.records[name].tokens)
        return state

    def restore_state(self, state):
        """Replace all live records from a journal snapshot."""
        self.records = {}
        for name in state:
            self.records[name] = Dataset(name, list(state[name]))
