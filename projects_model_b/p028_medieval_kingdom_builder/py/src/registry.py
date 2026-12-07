"""Indexed repository over structures with aggregate level counters."""

from domain import MAX_STRUCTURES, Structure, build_cost, kind_name


class Repository:
    """Thin indexed facade around the kingdom structure list."""

    def __init__(self, kingdom):
        self.kingdom = kingdom

    def ready(self):
        """True when the kingdom has been initialized."""
        return self.kingdom.initialized

    def count(self):
        """Number of structures currently standing."""
        return len(self.kingdom.structures)

    def full(self):
        """True when no further structures may be appended."""
        return self.count() >= MAX_STRUCTURES

    def add(self, kind):
        """Append a level-1 structure and return it, or None when capped."""
        if self.full():
            return None
        item = Structure(self.kingdom.next_id, kind, 1)
        self.kingdom.next_id += 1
        self.kingdom.structures.append(item)
        return item

    def find(self, sid):
        """Locate a structure by id, or None when absent."""
        for item in self.kingdom.structures:
            if item.sid == sid:
                return item
        return None

    def level_sum(self, kind):
        """Summed levels of one structure type."""
        total = 0
        for item in self.kingdom.structures:
            if item.kind == kind:
                total += item.level
        return total

    def affordable(self, cost):
        """True when the treasury covers a (gold, wood, stone) cost tuple."""
        gold, wood, stone = cost
        realm = self.kingdom
        return realm.gold >= gold and realm.wood >= wood and realm.stone >= stone

    def pay(self, cost):
        """Deduct a cost tuple from the treasury."""
        gold, wood, stone = cost
        self.kingdom.gold -= gold
        self.kingdom.wood -= wood
        self.kingdom.stone -= stone

    def labels(self):
        """Human readable type labels for every structure."""
        return [kind_name(item.kind) for item in self.kingdom.structures]
