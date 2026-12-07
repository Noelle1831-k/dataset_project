"""Indexed repository for experiences plus aggregate catalog counters."""


class Repository:
    """Insertion-ordered id -> Experience map with lookup and rollup helpers."""

    def __init__(self):
        self._items = {}
        self.registrations = 0
        self.removals = 0

    def add(self, exp):
        """Index one entity under its identifier."""
        self._items[exp.ident] = exp
        self.registrations += 1
        return exp

    def get(self, ident):
        """Return the entity or None when the identifier is unknown."""
        return self._items.get(ident)

    def has(self, ident):
        """Membership test used by duplicate-id policy."""
        return ident in self._items

    def remove(self, ident):
        """Drop an entity and count the removal."""
        exp = self._items.pop(ident, None)
        if exp is not None:
            self.removals += 1
        return exp

    def entries(self):
        """Materialize catalog order for search and metrics passes."""
        return list(self._items.values())

    def __len__(self):
        return len(self._items)

    def total_slots(self):
        """Sum of remaining slots across every listing."""
        total = 0
        for exp in self._items.values():
            total += exp.slots
        return total

    def total_cost(self):
        """Sum of list prices, in integer cents."""
        total = 0
        for exp in self._items.values():
            total += exp.cost
        return total

    def total_revenue(self):
        """Sum of booked revenue, in integer cents."""
        total = 0
        for exp in self._items.values():
            total += exp.revenue
        return total
