"""Indexed product repository with aggregate warehouse counters."""

from domain import DomainError, stock_status, STATUS_LOW, STATUS_OUT


class Registry:
    """Dictionary-backed inventory keyed by unique SKU."""

    def __init__(self):
        self._items = {}

    def add(self, item):
        if item.sku in self._items:
            raise DomainError("DUP")
        self._items[item.sku] = item

    def find(self, sku):
        return self._items.get(sku)

    def get(self, sku):
        item = self._items.get(sku)
        if item is None:
            raise DomainError("NOTFOUND")
        return item

    def put(self, item):
        self._items[item.sku] = item

    def remove(self, sku):
        if sku in self._items:
            del self._items[sku]

    def sorted_items(self):
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return len(self._items)

    def total_units(self):
        return sum(item.stock for item in self._items.values())

    def total_value(self):
        return sum(item.value() for item in self._items.values())

    def low_count(self):
        return sum(1 for item in self._items.values()
                   if stock_status(item) == STATUS_LOW)

    def out_count(self):
        return sum(1 for item in self._items.values()
                   if stock_status(item) == STATUS_OUT)
