"""Indexed item repository with aggregate counters."""

from domain import status_of


class Registry:
    """Dict-backed inventory index keyed by item id."""

    def __init__(self):
        self._items = {}
        self._sequence = 0

    def size(self):
        """Number of resident stacks."""
        return len(self._items)

    def next_sequence(self):
        """Monotonic insertion counter used for stable snapshots."""
        self._sequence += 1
        return self._sequence

    def get(self, item_id):
        """Return the live item or None."""
        return self._items.get(item_id)

    def has(self, item_id):
        """Membership probe without raising."""
        return item_id in self._items

    def insert(self, item):
        """Store a new stack, replacing nothing (callers pre-check duplicates)."""
        self._items[item.item_id] = item
        return item

    def delete(self, item_id):
        """Drop a stack; returns the removed item or None."""
        return self._items.pop(item_id, None)

    def ordered(self):
        """Ascending id order, the canonical listing order."""
        return sorted(self._items.values(), key=lambda entry: entry.item_id)

    def ids(self):
        """Sorted identifier list for reports."""
        return sorted(self._items.keys())

    def category_histogram(self):
        """Count of resident stacks per category, empty buckets omitted."""
        buckets = {}
        for entry in self._items.values():
            buckets[entry.category] = buckets.get(entry.category, 0) + 1
        return buckets

    def total_units(self):
        """Summed quantity across every stack."""
        total = 0
        for entry in self._items.values():
            total += entry.qty
        return total

    def total_worth(self):
        """Summed unit value across every stack."""
        total = 0
        for entry in self._items.values():
            total += entry.value
        return total

    def expired_count(self, clock):
        """Count stacks whose expiry tick has already passed."""
        total = 0
        for entry in self._items.values():
            if status_of(entry, clock) == "EXPIRED":
                total += 1
        return total
