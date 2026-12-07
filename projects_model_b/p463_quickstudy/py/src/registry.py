"""Indexed summary repository with deterministic aggregate counters."""

from domain import Summary


class Registry:
    """Primary key index from summary id to Summary entity."""

    def __init__(self):
        self.items = {}
        self.adds = 0
        self.updates = 0
        self.removes = 0

    def contains(self, sid):
        """Return True when the identifier is already registered."""
        return sid in self.items

    def get(self, sid):
        """Look up one summary, or None."""
        return self.items.get(sid)

    def insert(self, summary):
        """Insert or overwrite a summary; True when a new id was created."""
        created = summary.sid not in self.items
        self.items[summary.sid] = summary
        if created:
            self.adds += 1
        return created

    def remove(self, sid):
        """Delete a summary by id; True when something was removed."""
        if sid not in self.items:
            return False
        del self.items[sid]
        self.removes += 1
        return True

    def count(self):
        """Current number of registered summaries."""
        return len(self.items)

    def records(self):
        """All records in ascending id order for stable downstream scans."""
        ordered = []
        for sid in sorted(self.items):
            ordered.append(self.items[sid])
        return ordered

    def totals(self):
        """Aggregate counters for diagnostics and reports."""
        return (self.adds, self.updates, self.removes, self.count())
