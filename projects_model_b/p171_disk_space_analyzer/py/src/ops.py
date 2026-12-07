"""Stateful disk mutations with size-alert policy."""
from domain import build_entry, should_alert
from journal import Change


class OperationEngine:
    """Mutation facade coordinating registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _alert(self, entry):
        if should_alert(entry):
            return "ALERT path=%s threshold=1000000" % entry.path
        return None

    def add(self, path: str, size: int, kind: str):
        if self.registry.get(path) is not None:
            return "ERR EXISTS", None
        entry = build_entry(path, size, kind)
        if entry is None:
            return "ERR ARG", None
        self.journal.record(Change(path, False, 0, ""))
        if not self.registry.put(entry):
            return "ERR BOUNDS", None
        return "OK ADD path=%s size=%d" % (path, size), self._alert(entry)

    def update(self, path: str, size: int):
        old = self.registry.get(path)
        if old is None:
            return "ERR NOT_FOUND", None
        entry = build_entry(path, size, old.kind)
        if entry is None:
            return "ERR ARG", None
        self.journal.record(Change(path, True, old.size, old.kind))
        self.registry.put(entry)
        return "OK UPDATE path=%s size=%d" % (path, size), self._alert(entry)

    def remove(self, path: str):
        old = self.registry.get(path)
        if old is None:
            return "ERR NOT_FOUND", None
        self.journal.record(Change(path, True, old.size, old.kind))
        self.registry.discard(path)
        return "OK REMOVE path=%s" % path, None

    def rollback(self, steps: int):
        if self.journal.depth() == 0:
            return "ERR EMPTY", None
        restored = self.journal.replay(self.registry, steps)
        return "OK ROLLBACK steps=%d restored=%d" % (steps, restored), None
