"""Indexed territory repository with ownership and aggregate helpers."""

from domain import OWNER_PLAYER, Territory


class Registry:
    """Ordered map of territory id -> entity, safe to clone for snapshots."""

    def __init__(self, territories=None):
        self.by_id = {}
        self.order = []
        for territory in territories or []:
            self.add(territory)

    def add(self, territory):
        if territory.tid not in self.by_id:
            self.order.append(territory.tid)
        self.by_id[territory.tid] = territory

    def get(self, tid):
        return self.by_id.get(tid)

    def all(self):
        return [self.by_id[tid] for tid in sorted(self.order)]

    def owned(self):
        return [t for t in self.all() if t.owner == OWNER_PLAYER]

    def owned_count(self):
        return len(self.owned())

    def total_troops(self):
        return sum(t.troops for t in self.owned())

    def income(self):
        return sum(t.resource * 2 for t in self.owned())

    def clone(self):
        return Registry([t.clone() for t in self.all()])

    def counters(self):
        return {"count": len(self.order), "owned": self.owned_count()}
