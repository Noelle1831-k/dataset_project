"""Mutation history and exact newest-first rollback replay."""
from collections import namedtuple

Entry = namedtuple("Entry", "kind trip_id snapshot")


class JournalLog:
    """Bounded-by-input history of successful state mutations."""
    def __init__(self):
        self._entries = []

    def record_add(self, trip):
        self._entries.append(Entry("add", trip.id, None))

    def record_update(self, before):
        self._entries.append(Entry("update", before.id, before.copy()))

    def record_remove(self, before):
        self._entries.append(Entry("remove", before.id, before.copy()))

    def depth(self):
        return len(self._entries)

    def rollback(self, registry, steps):
        """Reverse exactly `steps` mutations, all-or-nothing."""
        if steps < 1 or steps > len(self._entries):
            return "EMPTY"
        for _ in range(steps):
            entry = self._entries.pop()
            if entry.kind == "add":
                registry.restore(entry.trip_id, None)
            else:
                registry.restore(entry.trip_id, entry.snapshot)
        return ""
