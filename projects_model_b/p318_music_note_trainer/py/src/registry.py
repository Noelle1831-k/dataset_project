"""Indexed exercise repository with aggregate counters and latency samples."""

from domain import Exercise


class Registry:
    """Insertion-ordered repository keyed by exercise id."""

    def __init__(self):
        self.items = {}
        self.order = []
        self.latencies = []

    def add(self, ex):
        self.items[ex.eid] = ex
        self.order.append(ex.eid)

    def remove(self, eid):
        if eid in self.items:
            del self.items[eid]
            self.order.remove(eid)
            return True
        return False

    def get(self, eid):
        return self.items.get(eid)

    def has(self, eid):
        return eid in self.items

    def count(self):
        return len(self.items)

    def ids(self):
        return list(self.order)

    def record_latency(self, latency):
        self.latencies.append(latency)

    def latency_count(self):
        return len(self.latencies)

    def truncate_latency(self, size):
        """Drop samples beyond the given size so rollback stays exact."""
        if size < 0:
            size = 0
        del self.latencies[size:]

    def total_attempts(self):
        return sum(ex.attempts for ex in self.items.values())

    def total_correct(self):
        return sum(ex.correct for ex in self.items.values())

    def latency_total(self):
        return sum(ex.latency_total for ex in self.items.values())

    def sorted_ids(self):
        return sorted(self.items.keys())


def find_by_mode(registry, mode):
    """Collect exercises of one numeric mode in insertion order."""
    found = []
    for eid in registry.ids():
        ex = registry.get(eid)
        if ex is not None and ex.mode == mode:
            found.append(ex)
    return found
