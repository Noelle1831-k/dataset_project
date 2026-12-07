"""Stateful mutation operations and rollback policy."""
from domain import build_dataset
from journal import JournalLog
from registry import Registry

class OperationEngine:
    """Owns the repository and its journal; returns protocol-ready lines."""
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog(self.registry.export_state())

    def register(self, name, raw):
        dataset = build_dataset(name, raw)
        if dataset is None:
            return None, "BAD_ARG"
        if not self.registry.register(dataset):
            return None, "EXISTS"
        self.journal.record("REGISTER " + name, self.registry.export_state())
        return "OK REGISTER {} n={}".format(name, dataset.size()), None

    def update(self, name, raw):
        dataset = build_dataset(name, raw)
        if dataset is None:
            return None, "BAD_ARG"
        if not self.registry.update(dataset):
            return None, "NOT_FOUND"
        self.journal.record("UPDATE " + name, self.registry.export_state())
        return "OK UPDATE {} n={}".format(name, dataset.size()), None

    def remove(self, name):
        if not self.registry.remove(name):
            return None, "NOT_FOUND"
        self.journal.record("REMOVE " + name, self.registry.export_state())
        return "OK REMOVE {}".format(name), None

    def rollback(self, steps):
        result = self.journal.rollback(steps)
        if result is None:
            return None, "RANGE"
        state, version = result
        self.registry.restore_state(state)
        line = "OK ROLLBACK {} version={} datasets={}".format(
            steps, version, self.registry.count())
        return line, None
