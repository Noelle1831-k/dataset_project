"""Mutation journal and deterministic rollback replay."""

from domain import clone_entity


class JournalLog:
    """Stores enough prior state to reverse every successful mutation."""

    def __init__(self):
        self.records = []

    def record_register(self, ident):
        """Record the creation of an entity; undo removes it again."""
        self.records.append({"ident": ident, "before": None})

    def record_mutation(self, entity):
        """Snapshot an entity before a risk, name, or status change."""
        self.records.append({"ident": entity.ident,
                             "before": clone_entity(entity)})

    def size(self):
        """Number of replayable state changes."""
        return len(self.records)

    def replay(self, registry, count):
        """Undo count records in LIFO order, restoring prior snapshots."""
        if count > len(self.records):
            return 0, "NO_HISTORY"
        restored = 0
        for _index in range(count):
            record = self.records.pop()
            before = record["before"]
            if before is None:
                registry.remove(record["ident"])
            else:
                registry.put(clone_entity(before))
            restored += 1
        return restored, None
