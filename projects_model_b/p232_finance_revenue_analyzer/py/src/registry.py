"""Indexed repository for revenue sources and aggregate counters."""
from domain import clone_source


class Registry:
    """Keeps insertion-independent sources keyed by stable id."""

    def __init__(self):
        self.sources = {}

    def add(self, source):
        if source.source_id in self.sources:
            raise ValueError("duplicate")
        self.sources[source.source_id] = source

    def get(self, source_id):
        return self.sources.get(source_id)

    def remove(self, source_id):
        return self.sources.pop(source_id, None)

    def values(self):
        return list(self.sources.values())

    def count(self):
        return len(self.sources)

    def total_revenue(self):
        return sum(item.revenue for item in self.sources.values())

    def total_target(self):
        return sum(item.target for item in self.sources.values())

    def snapshot(self):
        return {key: clone_source(value) for key, value in self.sources.items()}

    def restore(self, snapshot):
        self.sources = {key: clone_source(value)
                        for key, value in snapshot.items()}
