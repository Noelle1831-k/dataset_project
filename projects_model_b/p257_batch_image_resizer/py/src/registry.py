"""Indexed image repository with aggregate counters and state snapshots."""

from domain import ImageRecord


class Repository:
    """Dictionary-backed entity store keyed by stable image identifier."""

    def __init__(self):
        self.items = {}
        self.mutation_count = 0

    def get(self, ident):
        """Look up a record without raising on misses."""
        return self.items.get(ident)

    def add(self, record):
        """Insert a unique record, returning false for duplicate IDs."""
        if record.ident in self.items:
            return False
        self.items[record.ident] = record
        self.mutation_count += 1
        return True

    def remove(self, ident):
        """Delete an existing record and report whether it was present."""
        if ident not in self.items:
            return False
        del self.items[ident]
        self.mutation_count += 1
        return True

    def values(self):
        """Return a shallow list of records in insertion order."""
        return list(self.items.values())

    def count(self):
        """Number of currently registered jobs."""
        return len(self.items)

    def resized_count(self):
        """Number of jobs that have at least one planned resize."""
        total = 0
        for record in self.items.values():
            if record.resized:
                total += 1
        return total

    def snapshot(self):
        """Capture a detached serializable state for the journal."""
        return [record.to_state() for record in self.items.values()]

    def restore(self, states):
        """Replace the index with a previously captured journal state."""
        self.items = {}
        for state in states:
            record = ImageRecord.from_state(state)
            self.items[record.ident] = record
        self.mutation_count += 1
