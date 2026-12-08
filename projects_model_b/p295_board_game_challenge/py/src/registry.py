"""Indexed in-memory repository of challenge entities."""

class Registry:
    def __init__(self):
        self._items = {}
        self._order = []

    def add(self, challenge):
        if challenge.cid in self._items:
            return False
        self._items[challenge.cid] = challenge
        self._order.append(challenge.cid)
        return True

    def get(self, cid):
        return self._items.get(cid)

    def contains(self, cid):
        return cid in self._items

    def all(self):
        return [self._items[cid] for cid in self._order]

    def total(self):
        return len(self._order)

    def count_status(self, status):
        total = 0
        for item in self.all():
            if item.status == status:
                total += 1
        return total

    def counts(self):
        return {status: self.count_status(status) for status in ("active", "completed", "failed")}
