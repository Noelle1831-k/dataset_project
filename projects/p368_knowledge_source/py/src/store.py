"""Entity storage, cloning, and identifier lookup."""


class Item:
    __slots__ = ("ident", "title", "category", "year", "rating", "bookmark", "highlight", "notes")

    def __init__(self, ident, title, category, year, rating):
        self.ident = ident
        self.title = title
        self.category = category
        self.year = year
        self.rating = rating
        self.bookmark = 0
        self.highlight = 0
        self.notes = []

    def clone(self):
        copied = Item(self.ident, self.title, self.category, self.year, self.rating)
        copied.bookmark = self.bookmark
        copied.highlight = self.highlight
        copied.notes = list(self.notes)
        return copied

    def note_count(self):
        return len(self.notes)


class Store:
    def __init__(self, capacity=256):
        self.capacity = capacity
        self.items = {}

    def count(self):
        return len(self.items)

    def find(self, ident):
        return self.items.get(ident)

    def exists(self, ident):
        return ident in self.items

    def insert(self, item):
        if len(self.items) >= self.capacity:
            return False
        self.items[item.ident] = item
        return True

    def remove(self, ident):
        if ident not in self.items:
            return False
        del self.items[ident]
        return True

    def clone_data(self):
        data = {}
        for ident, item in self.items.items():
            data[ident] = item.clone()
        return data

    def restore_data(self, data):
        self.items = {}
        for ident, item in data.items():
            self.items[ident] = item.clone()

    def all_items(self):
        return list(self.items.values())

    def selected(self, category=None):
        result = []
        for item in self.items.values():
            if category is None or item.category.lower() == category.lower():
                result.append(item)
        return result
