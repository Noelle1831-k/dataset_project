"""Entity container, indexing and capacity limits for the loot inventory."""

MAX_ITEMS = 4096
MAX_QTY = 9999
MAX_VALUE = 999999
MAX_EXPIRES = 99999


class Item:
    """One tracked loot stack."""

    def __init__(self, item_id, name, cat, qty, value, expires):
        self.item_id = item_id
        self.name = name
        self.cat = cat
        self.qty = qty
        self.value = value
        self.expires = expires

    def total(self):
        return self.qty * self.value

    def status(self):
        return "ACTIVE" if self.expires > 0 else "EXPIRED"

    def copy(self):
        return Item(self.item_id, self.name, self.cat, self.qty,
                    self.value, self.expires)

    def fields(self):
        return [self.item_id, self.name, self.cat, self.qty,
                self.value, self.expires]


class Store:
    """Dict-backed inventory keyed by positive integer item id."""

    def __init__(self):
        self.items = {}
        self.revision = 0

    def clear(self):
        self.items = {}
        self.revision = 0

    def size(self):
        return len(self.items)

    def at_capacity(self):
        return len(self.items) >= MAX_ITEMS

    def has(self, item_id):
        return item_id in self.items

    def get(self, item_id):
        return self.items.get(item_id, None)

    def put(self, item):
        self.items[item.item_id] = item
        self.revision += 1

    def drop(self, item_id):
        if item_id in self.items:
            del self.items[item_id]
            self.revision += 1

    def ids(self):
        """Ascending id order guarantees stable, language-neutral output."""
        out = []
        for key in self.items.keys():
            out.append(key)
        out.sort()
        return out

    def all_items(self):
        out = []
        for key in self.ids():
            out.append(self.items[key])
        return out

    def snapshot(self, item_id):
        item = self.get(item_id)
        return None if item is None else item.copy()

    def total_value(self):
        acc = 0
        for item in self.all_items():
            acc += item.total()
        return acc

    def total_qty(self):
        acc = 0
        for item in self.all_items():
            acc += item.qty
        return acc

    def count_expired(self):
        n = 0
        for item in self.all_items():
            if item.expires == 0:
                n += 1
        return n
