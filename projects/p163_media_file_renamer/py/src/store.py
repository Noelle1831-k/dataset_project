"""Catalogue container: capacity, lookup, ordering and snapshots."""

import parser as pr

MAX_ITEMS = 256


class Store:
    """Ordered media records plus the live undo stack."""

    def __init__(self, limit=MAX_ITEMS):
        self.limit = limit
        self.items = []
        self.snaps = []

    def count(self):
        return len(self.items)

    def find(self, mid):
        for rec in self.items:
            if rec["id"] == mid:
                return rec
        return None

    def name_owner(self, name, skip_id=None):
        for rec in self.items:
            if rec["name"] == name and rec["id"] != skip_id:
                return rec["id"]
        return None

    def has_capacity(self):
        return len(self.items) < self.limit

    def insert(self, rec):
        if not self.has_capacity():
            raise pr.CmdError("FULL")
        self.items.append(rec)
        return rec

    def remove(self, mid):
        for idx in range(len(self.items)):
            if self.items[idx]["id"] == mid:
                return self.items.pop(idx)
        return None

    def snapshot(self):
        return [dict(rec) for rec in self.items]

    def restore(self, snap):
        self.items = [dict(rec) for rec in snap]

    def sorted_items(self):
        return sorted(self.items, key=lambda rec: rec["id"])

    def by_kind(self, kind):
        if kind == "ALL":
            return self.sorted_items()
        return [rec for rec in self.sorted_items() if rec["kind"] == kind]

    def kind_count(self, kind):
        total = 0
        for rec in self.items:
            if rec["kind"] == kind:
                total += 1
        return total
