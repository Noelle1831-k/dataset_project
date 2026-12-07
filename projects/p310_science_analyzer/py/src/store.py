class Item:
    __slots__ = ("ident", "metric", "value")

    def __init__(self, ident, metric, value):
        self.ident = ident
        self.metric = metric
        self.value = value

    def copy(self):
        return Item(self.ident, self.metric, self.value)


class Store:
    def __init__(self):
        self._items = {}

    def add(self, item):
        if item.ident in self._items:
            return False
        self._items[item.ident] = item
        return True

    def find(self, ident):
        return self._items.get(ident)

    def remove(self, ident):
        if ident not in self._items:
            return None
        return self._items.pop(ident)

    def update(self, ident, value):
        item = self._items.get(ident)
        if item is None:
            return None
        old_value = item.value
        item.value = value
        return old_value

    def restore(self, item):
        self._items[item.ident] = item.copy()

    def for_metric(self, metric):
        result = []
        for item in self._items.values():
            if item.metric == metric:
                result.append(item)
        return result

    def metrics(self):
        names = set()
        for item in self._items.values():
            names.add(item.metric)
        return sorted(names)

    def size(self):
        return len(self._items)
