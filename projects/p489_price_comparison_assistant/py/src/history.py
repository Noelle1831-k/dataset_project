"""Bounded undo log with inverse replay against the offer store."""

from mutations import restore, snapshot

HISTORY_CAP = 5000


class History:
    """Stack of reversible mutation records."""

    def __init__(self, capacity=HISTORY_CAP):
        self.capacity = capacity
        self.frames = []

    def depth(self):
        return len(self.frames)

    def record(self, rec):
        """Push a mutation record, dropping the oldest when saturated."""
        if self.capacity <= 0:
            return 0
        if len(self.frames) >= self.capacity:
            head = self.frames[1:]
            self.frames = head
        self.frames.append(rec)
        return 1

    def peek(self):
        if len(self.frames) == 0:
            return None
        return self.frames[-1]

    def _revert_update(self, store, rec):
        offer = store.get(rec["id"])
        if offer is None or rec["before"] is None:
            return 0
        prior = restore(rec["before"])
        offer.base = prior.base
        offer.ship = prior.ship
        offer.coupon = prior.coupon
        offer.stock = prior.stock
        offer.rating = prior.rating
        return 1

    def _revert_add(self, store, rec):
        if store.get(rec["id"]) is None:
            return 0
        store.remove(rec["id"])
        return 1

    def _revert_delete(self, store, rec):
        if store.get(rec["id"]) is not None:
            return 0
        if rec["before"] is None:
            return 0
        offer = restore(rec["before"])
        if store.full():
            return 0
        store.put(offer)
        return 1

    def undo(self, store, count):
        """Revert up to `count` transitions; returns how many were applied."""
        applied = 0
        steps = 0
        while steps < count and len(self.frames) > 0:
            rec = self.frames.pop()
            steps += 1
            kind = rec.get("kind")
            if kind == "update":
                applied += self._revert_update(store, rec)
            elif kind == "add":
                applied += self._revert_add(store, rec)
            elif kind == "delete":
                applied += self._revert_delete(store, rec)
        return applied

    def describe(self):
        """Compact trailer used by STATS JSON-free output."""
        if len(self.frames) == 0:
            return "-"
        rec = self.frames[-1]
        return str(rec.get("kind", "?")) + ":" + str(rec.get("id", "?"))
