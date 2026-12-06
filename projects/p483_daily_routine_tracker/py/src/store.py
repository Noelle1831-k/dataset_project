"""Routine entity container, indexing and snapshot cloning."""

from parser import AppError, parse_id


class Routine:
    """Mutable routine record with integer-only counters."""

    def __init__(self, rid, name, duration, priority, energy):
        self.rid = rid
        self.name = name
        self.duration = duration
        self.priority = priority
        self.energy = energy
        self.ok = 0
        self.skip = 0
        self.streak = 0
        self.total_min = 0

    def clone(self):
        copy = Routine(self.rid, self.name, self.duration, self.priority, self.energy)
        copy.ok = self.ok
        copy.skip = self.skip
        copy.streak = self.streak
        copy.total_min = self.total_min
        return copy

    def score(self):
        return self.priority * 1000 + self.energy * 10 + self.ok * 25 - self.skip * 15


class Store:
    """Map of routine ids plus cached sorted id listing."""

    def __init__(self):
        self.items = {}
        self.order = []
        self.dirty = True

    def touch(self):
        self.dirty = True

    def ids(self):
        if self.dirty:
            self.order = sorted(self.items.keys())
            self.dirty = False
        return self.order

    def get(self, raw_id):
        rid = parse_id(raw_id)
        found = self.items.get(rid)
        if found is None:
            raise AppError("ERR MISS")
        return found

    def has(self, rid):
        return rid in self.items

    def insert(self, routine):
        self.items[routine.rid] = routine
        self.touch()

    def remove(self, rid):
        if rid in self.items:
            del self.items[rid]
            self.touch()

    def size(self):
        return len(self.items)

    def snapshot(self):
        saved = {}
        for rid in self.ids():
            saved[rid] = self.items[rid].clone()
        return saved

    def restore(self, saved):
        rebuilt = {}
        for rid in sorted(saved.keys()):
            rebuilt[rid] = saved[rid].clone()
        self.items = rebuilt
        self.touch()

    def sorted_by_id(self):
        out = []
        for rid in self.ids():
            out.append(self.items[rid])
        return out
