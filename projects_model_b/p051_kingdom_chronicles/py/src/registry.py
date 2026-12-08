"""Indexed kingdom repository: lookup, ordering and aggregate counters."""
from domain import Kingdom


class Registry:
    """Insertion-ordered map of kingdom id -> entity plus a global turn clock."""

    def __init__(self):
        self._by_id = {}
        self._order = []
        self.turn = 0

    def size(self):
        return len(self._order)

    def has(self, kid):
        return kid in self._by_id

    def add(self, kingdom):
        """Insert a kingdom; duplicate ids are a contract violation."""
        if kingdom.kid in self._by_id:
            raise KeyError(kingdom.kid)
        self._by_id[kingdom.kid] = kingdom
        self._order.append(kingdom.kid)

    def get(self, kid):
        """Return the live entity or None when the id is unknown."""
        return self._by_id.get(kid)

    def remove(self, kid):
        """Detach a kingdom while preserving the order of its peers."""
        kingdom = self._by_id.pop(kid, None)
        if kingdom is None:
            return None
        self._order = [item for item in self._order if item != kid]
        return kingdom

    def restore(self, kid, kingdom):
        """Re-attach a snapshot, keeping its original insertion slot if possible."""
        if kid not in self._by_id:
            self._order.append(kid)
        self._by_id[kid] = kingdom

    def ids(self):
        return list(self._order)

    def all(self):
        """Materialise every kingdom in stable insertion order."""
        return [self._by_id[kid] for kid in self._order]

    def totals(self):
        """Aggregate resources across all realms, in one pass."""
        gold = 0
        grain = 0
        troops = 0
        for kingdom in self.all():
            gold += kingdom.gold
            grain += kingdom.grain
            troops += kingdom.troops
        return {"gold": gold, "grain": grain, "troops": troops}


def find_by_house(registry, house):
    """Case-sensitive house lookup helper used by filtered queries."""
    matches = []
    for kingdom in registry.all():
        if kingdom.house == house:
            matches.append(kingdom)
    return matches
