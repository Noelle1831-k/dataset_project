"""Stateful registration, mutation, and rollback policy."""

from domain import CAPACITY, Module
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Applies domain mutations while preserving a reversible history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, module):
        if self.registry.count() >= CAPACITY:
            return "FULL", None
        if self.registry.has(module.id):
            return "EXISTS", None
        self.journal.record(module.id, None)
        self.registry.add(module)
        line = (
            f"OK REGISTER id={module.id} total={module.total} "
            f"status={module.status} density={module.density}"
        )
        return None, line

    def update(self, record_id, field, value):
        current = self.registry.get(record_id)
        if current is None:
            return "NOTFOUND", None
        self.journal.record(record_id, current)
        values = {
            "loc": current.loc,
            "comments": current.comments,
            "blanks": current.blanks,
            "deps": current.deps,
        }
        values[field] = value
        updated = Module(record_id, current.lang, **values)
        self.registry.put(updated)
        line = f"OK UPDATE id={record_id} field={field} value={value} status={updated.status}"
        return None, line

    def remove(self, record_id):
        current = self.registry.get(record_id)
        if current is None:
            return "NOTFOUND", None
        self.journal.record(record_id, current)
        self.registry.remove(record_id)
        return None, f"OK REMOVE id={record_id} remaining={self.registry.count()}"

    def rollback(self, steps):
        if self.journal.depth() == 0:
            return "EMPTY", None
        applied = self.journal.rollback(self.registry, steps)
        return None, f"OK ROLLBACK applied={applied} journal={self.journal.depth()}"
