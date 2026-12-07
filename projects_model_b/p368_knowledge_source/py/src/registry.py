"""Indexed repository with versioned snapshots and aggregate counters."""

from domain import Source


class Repository:
    """Identifier-indexed source store owned by a single engine."""

    def __init__(self):
        self.data = {}
        self.version = 0

    def find(self, ident):
        return self.data.get(ident)

    def add(self, source):
        self.data[source.ident] = source

    def replace(self, source):
        self.data[source.ident] = source

    def remove(self, ident):
        self.data.pop(ident, None)

    def count(self):
        return len(self.data)

    def all(self):
        return list(self.data.values())

    def snapshot(self):
        """Return a deep-enough snapshot for journal replay."""
        records = [source.copy() for source in self.data.values()]
        return {"version": self.version, "records": records}

    def restore(self, snapshot):
        self.version = snapshot["version"]
        self.data = {}
        for record in snapshot["records"]:
            copy = record.copy()
            self.data[copy.ident] = copy

    def bump(self):
        self.version += 1
        return self.version

    def totals(self):
        return {
            "records": self.count(),
            "pages": sum(source.pages for source in self.data.values()),
            "quality": sum(source.quality for source in self.data.values()),
        }
